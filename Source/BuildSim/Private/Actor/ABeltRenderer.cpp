#include "Actor/ABeltRenderer.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/SimTypes.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "UObject/ConstructorHelpers.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameInstance.h"

// Belt body dimensions (uu). The engine cube is 100 units per axis, so scale
// factors divide by 100.
namespace
{
	constexpr float BeltBodyWidth = 32.f;
	constexpr float BeltBodyThickness = 6.f;
	constexpr float BeltBodyCenterZ = 4.f;
	constexpr float ItemZ = 16.f;
}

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

UInstancedStaticMeshComponent* ABeltRenderer::EnsureBeltBodyISM()
{
	if (BeltBodyISM) return BeltBodyISM;
	if (!DefaultMesh) return nullptr;

	BeltBodyISM = NewObject<UInstancedStaticMeshComponent>(this);
	BeltBodyISM->SetupAttachment(GetRootComponent());
	BeltBodyISM->RegisterComponent();
	BeltBodyISM->SetStaticMesh(DefaultMesh);
	// Same rule as GetISMFor: keep the component at unit scale; per-segment
	// stretch is baked into each instance transform.
	return BeltBodyISM;
}

void ABeltRenderer::RebuildBeltBodies()
{
	UInstancedStaticMeshComponent* ISM = EnsureBeltBodyISM();
	if (!ISM) return;

	ISM->ClearInstances();

	TArray<FTransform> Pending;
	for (const FLink& L : Logistics->GetLinks())
	{
		const FBeltState* Belt = Logistics->FindBelt(L.From, L.To);
		if (!Belt || Belt->Path.Num() < 2) continue;

		for (int32 i = 1; i < Belt->Path.Num(); ++i)
		{
			const FVector2D A = Belt->Path[i - 1];
			const FVector2D B = Belt->Path[i];
			const FVector2D Seg = B - A;
			const float SegLen = Seg.Size();
			if (SegLen <= KINDA_SMALL_NUMBER) continue;  // degenerate segment

			const FVector2D Mid = (A + B) * 0.5f;
			// Yaw around +Z so local +X points along the segment.
			const float YawRad = FMath::Atan2(Seg.Y, Seg.X);
			const FQuat Rot(FVector::UpVector, YawRad);

			// Stretch local X to the segment length; fixed width/thickness.
			const FVector Scale(SegLen / 100.f, BeltBodyWidth / 100.f, BeltBodyThickness / 100.f);
			Pending.Add(FTransform(Rot, FVector(Mid.X, Mid.Y, BeltBodyCenterZ), Scale));
		}
	}

	ISM->AddInstances(Pending, true);  // true = world space
}

void ABeltRenderer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!Logistics) return;

	// Belt bodies depend only on the link set; rebuild when it changes.
	const int32 LinksVersion = Logistics->GetLinksVersion();
	if (LinksVersion != LastLinksVersion)
	{
		LastLinksVersion = LinksVersion;
		RebuildBeltBodies();
	}

	// Items: clear every ISM. We rebuild transforms from scratch each frame;
	// the item count is small enough that this is cheaper than diffing.
	for (TPair<FName, UInstancedStaticMeshComponent*>& KVP : IsmsByItem)
	{
		if (KVP.Value) KVP.Value->ClearInstances();
	}

	// Per-ISMs accumulators (rebuild in batch for speed).
	TMap<FName, TArray<FTransform>> Pending;

	// Visual size equals the simulated item size so on-screen gaps match the
	// sim's spacing exactly (cube mesh is 100 units per axis).
	const FVector ItemScale(ULogisticsSubsystem::BeltItemSize / 100.f);

	Logistics->ForEachItemWorld([&](int32 FromId, int32 ToId, const FBeltState& Belt,
	                                FGameplayTag ItemTag, float Distance)
	{
		// Distance->world mapping is owned by the sim; never derive it here.
		const FVector2D Pos2D = Logistics->EvalBeltPosition(Belt, Distance);
		const FVector WorldPos(Pos2D.X, Pos2D.Y, ItemZ);
		Pending.FindOrAdd(ItemTag.GetTagName()).Add(FTransform(FQuat::Identity, WorldPos, ItemScale));
	});

	for (const auto& KVP : Pending)
	{
		if (UInstancedStaticMeshComponent* ISM = GetISMFor(KVP.Key))
		{
			ISM->AddInstances(KVP.Value, true);  // true = world space
		}
	}
}
