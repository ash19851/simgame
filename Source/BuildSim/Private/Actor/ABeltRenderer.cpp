#include "Actor/ABeltRenderer.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/SimTypes.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameInstance.h"

ABeltRenderer::ABeltRenderer()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	// Engine content cube — always available, ships with the engine.
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeFinder(
		TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	if (CubeFinder.Succeeded())
	{
		DefaultMesh = CubeFinder.Object;
	}
}

void ABeltRenderer::BeginPlay()
{
	Super::BeginPlay();

	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Sim = GI->GetSubsystem<USimRootSubsystem>();
			if (Sim)
			{
				Buildings = Sim->GetBuildings();
				Logistics = Sim->GetLogistics();
			}
		}
	}
}

UInstancedStaticMeshComponent* ABeltRenderer::GetISMFor(FName ItemTagName)
{
	const FName Key = ItemTagName;
	if (UInstancedStaticMeshComponent** Found = IsmsByItem.Find(Key))
	{
		return *Found;
	}

	if (!DefaultMesh) return nullptr;

	UInstancedStaticMeshComponent* ISM = NewObject<UInstancedStaticMeshComponent>(this);
	ISM->SetupAttachment(GetRootComponent());
	ISM->RegisterComponent();
	ISM->SetStaticMesh(DefaultMesh);

	// IMPORTANT: do NOT set component-level Scale (SetRelativeScale3D).
	// AddInstances(bWorldSpace=true) converts world coords through the
	// component's transform, and a non-unit component scale distorts the
	// positions. Keep the component at unit scale; bake the item size into
	// each instance's transform instead (see Tick).

	IsmsByItem.Add(Key, ISM);
	return ISM;
}

void ABeltRenderer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!Logistics || !Buildings) return;

	// First, clear every ISM. We rebuild transforms from scratch each frame;
	// the item count is small enough that this is cheaper than diffing.
	for (TPair<FName, UInstancedStaticMeshComponent*>& KVP : IsmsByItem)
	{
		if (KVP.Value) KVP.Value->ClearInstances();
	}

	// Per-ISMs accumulators (rebuild in batch for speed).
	TMap<FName, TArray<FTransform>> Pending;

	static bool bOneTimeDiag = true;

	Logistics->ForEachItemWorld([&](int32 FromId, int32 ToId, float Length,
	                                FGameplayTag ItemTag, float Distance)
	{
		const FBuildingInstance* A = Buildings->Find(FromId);
		const FBuildingInstance* B = Buildings->Find(ToId);
		if (!A || !B) return;

		const float Alpha = (Length > KINDA_SMALL_NUMBER) ? (Distance / Length) : 0.f;

		const FVector2D Dir = (B->Position - A->Position).GetSafeNormal();
		const FVector2D Start = A->Position + Dir * A->Radius;
		const FVector2D End   = B->Position - Dir * B->Radius;
		const FVector2D Pos2D = FMath::Lerp(Start, End, FMath::Clamp(Alpha, 0.f, 1.f));
		const FVector WorldPos(Pos2D.X, Pos2D.Y, 48.f);

		// Bake the item visual size into the instance transform. Cube mesh is
		// 100 units; 0.08 scale -> 8 unit items, small enough to read as dots.
		FTransform T(FQuat::Identity, WorldPos, FVector(0.08f));

		if (bOneTimeDiag)
		{
			UE_LOG(LogTemp, Warning, TEXT("DIAG item: A(%f,%f) B(%f,%f) L=%f D=%f alpha=%f -> world(%f,%f,%f)"),
				A->Position.X, A->Position.Y, B->Position.X, B->Position.Y,
				Length, Distance, Alpha, WorldPos.X, WorldPos.Y, WorldPos.Z);
		}

		Pending.FindOrAdd(ItemTag.GetTagName()).Add(T);
	});

	if (bOneTimeDiag)
	{
		bOneTimeDiag = false;
		UE_LOG(LogTemp, Warning, TEXT("DIAG BeltRenderer actor location=%s root transform=%s"),
			*GetActorLocation().ToString(),
			*GetRootComponent()->GetComponentTransform().ToString());
	}

	for (const auto& KVP : Pending)
	{
		if (UInstancedStaticMeshComponent* ISM = GetISMFor(KVP.Key))
		{
			ISM->AddInstances(KVP.Value, true);  // true = world space
		}
	}
}
