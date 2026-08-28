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
#include "Materials/MaterialInterface.h"
#include "Sound/SoundWave.h"
#include "Kismet/GameplayStatics.h"

namespace
{
	// Icon pulse (phase 20): miners bob continuously, factories only while
	// crafting. Z = BaseZ + sin(t * 2pi * f) * A.
	constexpr float IconPulseFreqHz = 1.2f;
	constexpr float IconPulseAmpUU = 6.f;
}

/** Plays a one-shot 2D ui sound from /Game/Art/Audio/S_<Name> (phase 21).
 *  Static-cached LoadObject; a missing asset warns once and stays silent
 *  (same pattern as the MIC loaders). */
static void PlayUiSound(UObject* WorldContext, const TCHAR* Name)
{
	static TMap<FName, USoundWave*> Cache;
	const FName Key(Name);
	USoundWave* Snd = nullptr;
	if (USoundWave** Cached = Cache.Find(Key))
	{
		Snd = *Cached;
	}
	else
	{
		Snd = LoadObject<USoundWave>(nullptr,
			*FString::Printf(TEXT("/Game/Art/Audio/S_%s.S_%s"), Name, Name));
		Cache.Add(Key, Snd);
		if (!Snd)
		{
			static bool bWarned = false;
			if (!bWarned)
			{
				bWarned = true;
				UE_LOG(LogTemp, Warning, TEXT("S_%s not found — ui sounds disabled"), Name);
			}
		}
	}
	if (Snd)
	{
		UGameplayStatics::PlaySound2D(WorldContext, Snd);
	}
}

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
	MeshPlane    = Load(TEXT("StaticMesh'/Engine/BasicShapes/Plane.Plane'"));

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
	PlayUiSound(this, TEXT("milestone"));  // ring-down chime (S_milestone)
	// FColor has no Gold constant; use RGB (golden milestone toast).
	GEngine->AddOnScreenDebugMessage(-1, 8.f, FColor(255, 215, 0),
		FString::Printf(TEXT("里程碑完成:%s"), *Name));
}

void ABuildingRenderer::HandleVictory()
{
	PlayUiSound(this, TEXT("victory"));  // arpeggio (S_victory)
	GEngine->AddOnScreenDebugMessage(-1, 15.f, FColor::Green,
		TEXT("胜利:全部里程碑完成!"));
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
	if (!Mesh)
	{
		return nullptr;
	}

	// NOTE: no RF_Transient — the item/belt ISMs (ABeltRenderer) are created
	// without it and render their MICs fine, while these transient building
	// ISMs rendered with the mesh-default material in -game runs. Empirically
	// aligned here; if you reintroduce RF_Transient, re-verify the tint.
	UInstancedStaticMeshComponent* ISM = NewObject<UInstancedStaticMeshComponent>(this);
	// Attach BEFORE registering so the component joins the scene graph.
	ISM->SetupAttachment(GetRootComponent());
	ISM->RegisterComponent();
	ISM->SetStaticMesh(Mesh);

	// Asset-driven tint: each building type renders with a pre-baked material
	// instance constant, MI_Building_<Leaf> on M_FlatTint, generated by
	// Content/Python/make_pixel_material.py (Leaf = last tag segment, e.g.
	// Building.Miner -> MI_Building_Miner). Runtime MID parameter overrides
	// proved unreliable here, so the color lives in the asset — zero
	// parameter resolution at runtime. Cached per-process; the ISM material
	// slot keeps each MIC GC-rooted once assigned. A missing asset falls back
	// to the mesh's own material with a one-shot warning (untinted grey).
	static TMap<FName, UMaterialInterface*> MicCache;
	const FName TagName = Type.GetTagName();
	UMaterialInterface* Mic = nullptr;
	if (UMaterialInterface** Cached = MicCache.Find(TagName))
	{
		Mic = *Cached;
	}
	else
	{
		FString Leaf = TagName.ToString();
		int32 DotPos = INDEX_NONE;
		if (Leaf.FindLastChar(TEXT('.'), DotPos) && DotPos + 1 < Leaf.Len())
		{
			Leaf = Leaf.RightChop(DotPos + 1);
		}
		Mic = LoadObject<UMaterialInterface>(nullptr,
			*FString::Printf(TEXT("/Game/Art/MI_Building_%s.MI_Building_%s"), *Leaf, *Leaf));
		MicCache.Add(TagName, Mic);
		if (!Mic)
		{
			static bool bWarned = false;
			if (!bWarned)
			{
				bWarned = true;
				UE_LOG(LogTemp, Warning, TEXT("MI_Building_%s not found — building tints fall back to the mesh material"), *Leaf);
			}
		}
	}
	if (!Mic)
	{
		Mic = Mesh->GetMaterial(0);
	}
	if (Mic)
	{
		ISM->SetMaterial(0, Mic);
	}

	IsmByType.Add(Type, ISM);
	return ISM;
}

UInstancedStaticMeshComponent* ABuildingRenderer::GetIconIsmFor(FGameplayTag Type)
{
	if (UInstancedStaticMeshComponent** Found = IconIsmByType.Find(Type))
	{
		return *Found;
	}
	if (!MeshPlane) return nullptr;

	UInstancedStaticMeshComponent* ISM = NewObject<UInstancedStaticMeshComponent>(this);
	ISM->SetupAttachment(GetRootComponent());
	ISM->RegisterComponent();
	ISM->SetStaticMesh(MeshPlane);

	// Icon MIC named after the building tag leaf:
	// Building.Miner -> /Game/Art/MI_Icon_Miner (see make_pixel_material.py).
	static TMap<FName, UMaterialInterface*> MicCache;
	const FName TagName = Type.GetTagName();
	UMaterialInterface* Mic = nullptr;
	if (UMaterialInterface** Cached = MicCache.Find(TagName))
	{
		Mic = *Cached;
	}
	else
	{
		FString Leaf = TagName.ToString();
		int32 DotPos = INDEX_NONE;
		if (Leaf.FindLastChar(TEXT('.'), DotPos) && DotPos + 1 < Leaf.Len())
		{
			Leaf = Leaf.RightChop(DotPos + 1);
		}
		Mic = LoadObject<UMaterialInterface>(nullptr,
			*FString::Printf(TEXT("/Game/Art/MI_Icon_%s.MI_Icon_%s"), *Leaf, *Leaf));
		MicCache.Add(TagName, Mic);
		if (!Mic)
		{
			static bool bWarned = false;
			if (!bWarned)
			{
				bWarned = true;
				UE_LOG(LogTemp, Warning, TEXT("MI_Icon_%s not found — building icons fall back to the plane material"), *Leaf);
			}
		}
	}
	if (Mic)
	{
		ISM->SetMaterial(0, Mic);
	}

	IconIsmByType.Add(Type, ISM);
	return ISM;
}

void ABuildingRenderer::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	if (!Buildings) return;

	//--- bodies: full rebuild only when the sim's data actually changed (not
	//    on count alone: a load with an identical count must still refresh) ---
	const int32 DataVersion = Buildings->GetDataVersion();
	if (DataVersion != LastDataVersion)
	{
		LastDataVersion = DataVersion;

		for (TPair<FGameplayTag, UInstancedStaticMeshComponent*>& KVP : IsmByType)
		{
			if (KVP.Value) KVP.Value->ClearInstances();
		}
		if (Buildings->Count() > 0)
		{
			const float CellSize = USimRootSubsystem::GridCellSize;

			// Bucket buildings by type (bodies only; icons live below).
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
	}

	//--- icons: rebuilt EVERY frame (mirrors ABeltRenderer's per-frame item
	//    rebuild) so the factory crafting flag is read live — it flips during
	//    production without any DataVersion change. Only the animated types'
	//    Z ever deviates from the static base.
	for (TPair<FGameplayTag, UInstancedStaticMeshComponent*>& KVP : IconIsmByType)
	{
		if (KVP.Value) KVP.Value->ClearInstances();
	}
	if (Buildings->Count() == 0) return;

	PulseTime += DeltaSeconds;
	const float PulseOffset = IconPulseAmpUU * FMath::Sin(
		PulseTime * 2.f * PI * IconPulseFreqHz);
	const float CellSize = USimRootSubsystem::GridCellSize;

	TMap<FGameplayTag, TArray<FTransform>> PendingIcons;
	for (const FBuildingInstance& B : Buildings->GetAll())
	{
		const UBuildingDataAsset* Def = Buildings->FindDefinition(B.Type);
		const bool bIsBelt = Def && Def->bIsBelt;
		if (bIsBelt) continue;  // belt nodes carry no icon

		// Who bobs: miners always (the rig's heartbeat), factories only while
		// crafting; splitter/sink stay put. Bodies never move.
		float OffsetZ = 0.f;
		if (Def && Def->MinedItem.IsValid())
		{
			OffsetZ = PulseOffset;
		}
		else if (Def && Def->Recipes.Num() > 0)
		{
			const FBuildingInstance* Live = Buildings->Find(B.Id);
			if (Live && Live->bCrafting)
			{
				OffsetZ = PulseOffset;
			}
		}

		// Flat quad hovering just above the body, 55% of the footprint so the
		// glyph leaves a rim. Identity rotation: the glyph stays readable from
		// the fixed camera regardless of building yaw. Base Z matches the
		// pre-animation builds: non-belt bodies are 100uu tall + 2uu hover.
		FIntPoint Cells(1, 1);
		if (Def) Cells = Def->FootprintCells;
		const float IconScale = FMath::Max(Cells.X, Cells.Y) * CellSize * 0.55f / 100.f;
		PendingIcons.FindOrAdd(B.Type).Add(FTransform(FQuat::Identity,
			FVector(B.Position.X, B.Position.Y, 100.f + 2.f + OffsetZ),
			FVector(IconScale)));
	}

	for (const auto& KVP : PendingIcons)
	{
		if (UInstancedStaticMeshComponent* ISM = GetIconIsmFor(KVP.Key))
		{
			ISM->AddInstances(KVP.Value, true);  // true = world space
		}
	}
}
