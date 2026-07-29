#include "Actor/ABuildingRenderer.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/SimTypes.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/SimGameplayTags.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/GameInstance.h"

ABuildingRenderer::ABuildingRenderer()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}

void ABuildingRenderer::BeginPlay()
{
	Super::BeginPlay();

	// Load the basic shapes at runtime so they're available even when this
	// actor is spawned dynamically after world init.
	auto Load = [](const TCHAR* Path) -> UStaticMesh*
	{
		return LoadObject<UStaticMesh>(nullptr, Path);
	};
	MeshCube     = Load(TEXT("StaticMesh'/Engine/BasicShapes/Cube.Cube'"));
	MeshSphere   = Load(TEXT("StaticMesh'/Engine/BasicShapes/Sphere.Sphere'"));
	MeshCylinder = Load(TEXT("StaticMesh'/Engine/BasicShapes/Cylinder.Cylinder'"));
	MeshCone     = Load(TEXT("StaticMesh'/Engine/BasicShapes/Cone.Cone'"));

	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Sim = GI->GetSubsystem<USimRootSubsystem>();
			if (Sim) Buildings = Sim->GetBuildings();
		}
	}
}

UStaticMesh* ABuildingRenderer::MeshFor(FGameplayTag Type) const
{
	// Distinct shapes per type so the player can tell buildings apart without
	// relying on material parameter names (which vary across UE versions).
	if (Type == FSimGameplayTags::Building_Miner())    return MeshCylinder; // tall cylinder
	if (Type == FSimGameplayTags::Building_Belt())     return MeshCube;     // small flat cube
	if (Type == FSimGameplayTags::Building_Factory())  return MeshCube;     // big cube
	if (Type == FSimGameplayTags::Building_Splitter()) return MeshSphere;   // sphere
	if (Type == FSimGameplayTags::Building_Sink())     return MeshCone;     // cone
	return MeshCube;
}

UInstancedStaticMeshComponent* ABuildingRenderer::GetIsmFor(FGameplayTag Type)
{
	if (UInstancedStaticMeshComponent** Found = IsmByType.Find(Type))
	{
		return *Found;
	}
	UStaticMesh* Mesh = MeshFor(Type);
	if (!Mesh) return nullptr;

	UInstancedStaticMeshComponent* ISM = NewObject<UInstancedStaticMeshComponent>(this, NAME_None, RF_Transient);
	// Attach BEFORE registering so the component joins the scene graph.
	ISM->SetupAttachment(GetRootComponent());
	ISM->RegisterComponent();
	ISM->SetStaticMesh(Mesh);

	IsmByType.Add(Type, ISM);
	return ISM;
}

void ABuildingRenderer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Buildings) return;

	const int32 Count = Buildings->Count();
	if (Count == LastSeenBuildingCount) return;
	LastSeenBuildingCount = Count;
	if (Count == 0) return;

	// Clear all ISMs.
	for (TPair<FGameplayTag, UInstancedStaticMeshComponent*>& KVP : IsmByType)
	{
		if (KVP.Value) KVP.Value->ClearInstances();
	}

	// Bucket buildings by type.
	TMap<FGameplayTag, TArray<FTransform>> Pending;
	for (const FBuildingInstance& B : Buildings->GetAll())
	{
		const UBuildingDataAsset* Def = Buildings->FindDefinition(B.Type);
		const float Scale = Def ? (Def->Radius / 50.f) : 1.f;
		// Buildings sit on the ground (Z=0); items flow above them at Z=48.
		FTransform T(FVector(B.Position.X, B.Position.Y, 0.f));
		T.SetScale3D(FVector(Scale));
		Pending.FindOrAdd(B.Type).Add(T);
	}

	for (const auto& KVP : Pending)
	{
		if (UInstancedStaticMeshComponent* ISM = GetIsmFor(KVP.Key))
		{
			ISM->AddInstances(KVP.Value, true);  // true = world space
		}
	}
}
