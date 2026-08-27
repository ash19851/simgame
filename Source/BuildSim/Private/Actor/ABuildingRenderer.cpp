#include "Actor/ABuildingRenderer.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/UProgressionSubsystem.h"
#include "Sim/SimTypes.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/SimGameplayTags.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Engine.h"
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

			// Progression notifications: golden milestone toast + green victory
			// splash. Presentation-only; the sim never knows we did this.
			if (UProgressionSubsystem* P = Sim ? Sim->GetProgression() : nullptr)
			{
				P->OnMilestoneCompleted.AddDynamic(this, &ABuildingRenderer::HandleMilestoneCompleted);
				P->OnVictory.AddDynamic(this, &ABuildingRenderer::HandleVictory);
			}
		}
	}
}

void ABuildingRenderer::HandleMilestoneCompleted(FGameplayTag MilestoneTag, FText DisplayName)
{
	const FString Name = DisplayName.IsEmpty() ? MilestoneTag.ToString() : DisplayName.ToString();
	// FColor has no Gold constant; use RGB (golden milestone toast).
	GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor(255, 215, 0),
		FString::Printf(TEXT("Milestone complete: %s"), *Name));
}

void ABuildingRenderer::HandleVictory()
{
	GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Green,
		TEXT("VICTORY: all milestones complete!"));
}

UStaticMesh* ABuildingRenderer::MeshFor(FGameplayTag Type) const
{
	// Distinct shapes per type so the player can tell buildings apart without
	// relying on material parameter names (which vary across UE versions).
	if (Type == FSimGameplayTags::Building_Miner())    return MeshCylinder; // tall cylinder
	if (Type == FSimGameplayTags::Building_MinerCopper()) return MeshCylinder; // tall cylinder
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

	// Rebuild only when the sim's data actually changed (not on count alone:
	// a load with an identical count must still refresh).
	const int32 DataVersion = Buildings->GetDataVersion();
	if (DataVersion == LastDataVersion) return;
	LastDataVersion = DataVersion;

	// Clear all ISMs (also covers the "everything removed" case).
	for (TPair<FGameplayTag, UInstancedStaticMeshComponent*>& KVP : IsmByType)
	{
		if (KVP.Value) KVP.Value->ClearInstances();
	}
	if (Buildings->Count() == 0) return;

	const float CellSize = USimRootSubsystem::GridCellSize;

	// Bucket buildings by type.
	TMap<FGameplayTag, TArray<FTransform>> Pending;
	for (const FBuildingInstance& B : Buildings->GetAll())
	{
		const UBuildingDataAsset* Def = Buildings->FindDefinition(B.Type);

		// Scale to the footprint. Cube mesh is 100 units per axis. Local X/Y
		// are scaled before the instance rotation is applied, so a rotated
		// non-square footprint lands correctly without axis swapping here.
		FIntPoint Cells(1, 1);
		if (Def) Cells = Def->FootprintCells;
		const float ScaleX = Cells.X * CellSize / 100.f;
		const float ScaleY = Cells.Y * CellSize / 100.f;
		// Belt nodes are flat slabs; everything else keeps a cube-tall Z.
		const bool bIsBelt = Def && Def->bIsBelt;
		const float ScaleZ = bIsBelt ? 0.1f : 1.f;

		// Buildings sit on the ground (Z=0); items flow above them at Z=16.
		const FQuat Rot(FVector::UpVector, FMath::DegreesToRadians(B.Rotation));
		Pending.FindOrAdd(B.Type).Add(FTransform(
			Rot, FVector(B.Position.X, B.Position.Y, 0.f), FVector(ScaleX, ScaleY, ScaleZ)));
	}

	for (const auto& KVP : Pending)
	{
		if (UInstancedStaticMeshComponent* ISM = GetIsmFor(KVP.Key))
		{
			ISM->AddInstances(KVP.Value, true);  // true = world space
		}
	}
}
