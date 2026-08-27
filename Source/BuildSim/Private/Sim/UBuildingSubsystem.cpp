#include "Sim/UBuildingSubsystem.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/USimRootSubsystem.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogBuildings, Log, All);

namespace
{
	/** Sentinel stored on defs meaning "no port override" (see UBuildingDataAsset). */
	const FVector2D UnsetPortLocal(-1.f, -1.f);

	/**
	 * Rotates a 2D offset by a quantized yaw (0/90/180/270). Matches UE yaw
	 * semantics: successive +90 steps map +X -> +Y -> -X -> -Y. Exact axis
	 * swaps, no trig drift.
	 */
	FVector2D RotateOffsetByYaw(FVector2D Offset, float Rotation)
	{
		float Norm = FMath::Fmod(Rotation, 360.f);
		if (Norm < 0.f) Norm += 360.f;
		switch (FMath::RoundToInt32(Norm / 90.f) % 4)
		{
			case 1:  return FVector2D(-Offset.Y,  Offset.X);
			case 2:  return FVector2D(-Offset.X, -Offset.Y);
			case 3:  return FVector2D( Offset.Y, -Offset.X);
			default: return Offset;
		}
	}
}

void UBuildingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	UE_LOG(LogBuildings, Log, TEXT("UBuildingSubsystem::Initialize"));
	NextId = 0;
}

void UBuildingSubsystem::Deinitialize()
{
	ClearAll();
}

const UBuildingDataAsset* UBuildingSubsystem::FindDefinition(FGameplayTag Type) const
{
	if (!Type.IsValid()) return nullptr;

	// programmatic registrations win over asset-registry lookups
	if (const UBuildingDataAsset* const* Override = SyntheticDefs.Find(Type))
	{
		return *Override;
	}

	if (const UBuildingDataAsset* const* Found = DefCache.Find(Type))
	{
		return *Found;
	}

	// Discover via asset registry: look for primary assets tagged with this tag.
	FARFilter Filter;
	Filter.ClassPaths.Add(UBuildingDataAsset::StaticClass()->GetClassPathName());
	Filter.TagsAndValues.Add(FName("BuildingTag"), Type.ToString());

	const UAssetManager& AssetManager = UAssetManager::Get();
	TArray<FAssetData> AssetData;
	AssetManager.GetAssetRegistry().GetAssets(Filter, AssetData);

	const UBuildingDataAsset* Found = nullptr;
	for (const FAssetData& Data : AssetData)
	{
		if (const UBuildingDataAsset* Def = Cast<UBuildingDataAsset>(Data.GetAsset()))
		{
			Found = Def;
			break;
		}
	}

	DefCache.Add(Type, Found);
	return Found;
}

void UBuildingSubsystem::RegisterDefinition(const UBuildingDataAsset* Def)
{
	if (!Def || !Def->BuildingTag.IsValid()) return;
	SyntheticDefs.Add(Def->BuildingTag, Def);
	// also drop any stale cache entry so the override takes effect immediately
	DefCache.Remove(Def->BuildingTag);
}

int32 UBuildingSubsystem::Place(FGameplayTag Type, FVector2D Position, float Rotation)
{
	if (!Type.IsValid())
	{
		UE_LOG(LogBuildings, Error, TEXT("Place: received invalid (None) building tag. "
			"Make sure FSimGameplayTags::Register() was called at module startup."));
		return INDEX_NONE;
	}

	const UBuildingDataAsset* Def = FindDefinition(Type);
	if (!Def)
	{
		UE_LOG(LogBuildings, Warning, TEXT("Place: no definition registered for tag %s. "
			"Either register a synthetic def via RegisterDefinition() or author a UBuildingDataAsset."), *Type.ToString());
		return INDEX_NONE;
	}

	// Grid placement: snap the footprint center to the grid, quantize the
	// rotation to 90-degree steps, then reject footprint AABB overlaps.
	const FVector2D SnappedPos = SnapToGrid(Position);
	const float SnappedRot = QuantizeRotation(Rotation);

	if (!IsFootprintFree(SnappedPos, Def->FootprintCells, SnappedRot))
	{
		UE_LOG(LogBuildings, Verbose, TEXT("Place: location occupied for %s"), *Type.ToString());
		return INDEX_NONE;
	}

	FBuildingInstance B;
	B.Id       = NextId++;
	B.Type     = Type;
	B.Position = SnappedPos;
	B.Rotation = SnappedRot;
	B.Radius   = Def->Radius;

	// Auto-assign recipe if requested.
	if (Def->bAutoAssignFirstRecipe && Def->Recipes.Num() > 0)
	{
		B.RecipeId = 0;
	}

	Buildings.Add(MoveTemp(B));
	const int32 NewIdx = Buildings.Num() - 1;
	BuildingIndexMap.Add(Buildings[NewIdx].Id, NewIdx);

	// spatial grid insert
	const FIntPoint Cell(SnappedPos.X / SpatialCellSize, SnappedPos.Y / SpatialCellSize);
	SpatialGrid.FindOrAdd(Cell).Add(Buildings[NewIdx].Id);

	UE_LOG(LogBuildings, Log, TEXT("Placed building %d (%s) at (%.0f, %.0f) rot %.0f"),
		Buildings[NewIdx].Id, *Type.ToString(), SnappedPos.X, SnappedPos.Y, SnappedRot);

	++DataVersion;
	OnPlaced.Broadcast(Buildings[NewIdx].Id, Type);
	return Buildings[NewIdx].Id;
}

bool UBuildingSubsystem::Remove(int32 Id)
{
	const int32* IdxPtr = BuildingIndexMap.Find(Id);
	if (!IdxPtr) return false;

	const int32 Idx = *IdxPtr;

	// notify logistics so it can drop edges touching this id
	if (ULogisticsSubsystem* Log = GetGameInstance()->GetSubsystem<ULogisticsSubsystem>())
	{
		Log->OnBuildingRemoved(Id);
	}

	// remove from spatial grid
	const FIntPoint Cell(Buildings[Idx].Position.X / SpatialCellSize, Buildings[Idx].Position.Y / SpatialCellSize);
	if (TArray<int32>* Bucket = SpatialGrid.Find(Cell))
	{
		Bucket->RemoveSingle(Id);
		if (Bucket->Num() == 0) SpatialGrid.Remove(Cell);
	}

	// swap-remove
	const int32 LastId = Buildings.Last().Id;
	Buildings.RemoveAtSwap(Idx);
	if (Idx < Buildings.Num()) // we actually swapped
	{
		BuildingIndexMap.Add(LastId, Idx);   // re-map moved element
	}
	BuildingIndexMap.Remove(Id);

	++DataVersion;
	OnRemoved.Broadcast(Id);
	UE_LOG(LogBuildings, Log, TEXT("Removed building %d"), Id);
	return true;
}

bool UBuildingSubsystem::SetRecipe(int32 Id, int32 RecipeIndex)
{
	FBuildingInstance* B = FindMut(Id);
	if (!B) return false;

	const UBuildingDataAsset* Def = FindDefinition(B->Type);
	if (!Def || RecipeIndex < 0 || RecipeIndex >= Def->Recipes.Num()) return false;

	B->RecipeId = RecipeIndex;
	B->Progress = 0.f;
	B->bCrafting = false;
	return true;
}

const FBuildingInstance* UBuildingSubsystem::Find(int32 Id) const
{
	const int32* Idx = BuildingIndexMap.Find(Id);
	return Idx ? &Buildings[*Idx] : nullptr;
}

FBuildingInstance* UBuildingSubsystem::FindMut(int32 Id)
{
	const int32* Idx = BuildingIndexMap.Find(Id);
	return Idx ? &Buildings[*Idx] : nullptr;
}

FVector2D UBuildingSubsystem::SnapToGrid(FVector2D Position)
{
	const float CS = USimRootSubsystem::GridCellSize;
	return FVector2D(
		FMath::RoundToFloat(Position.X / CS) * CS,
		FMath::RoundToFloat(Position.Y / CS) * CS);
}

float UBuildingSubsystem::QuantizeRotation(float Rotation)
{
	float Norm = FMath::Fmod(Rotation, 360.f);
	if (Norm < 0.f) Norm += 360.f;
	const float Quantized = FMath::RoundToFloat(Norm / 90.f) * 90.f;
	return FMath::Fmod(Quantized, 360.f);  // maps a wrapped 360 back to 0
}

FVector2D UBuildingSubsystem::GetFootprintHalfExtent(FIntPoint FootprintCells, float Rotation)
{
	const int32 CellsX = FMath::Max(1, FootprintCells.X);
	const int32 CellsY = FMath::Max(1, FootprintCells.Y);
	float Norm = FMath::Fmod(Rotation, 360.f);
	if (Norm < 0.f) Norm += 360.f;
	// Rotation is quantized to 90-degree steps; odd steps swap the axes.
	const bool bSwapAxes = (FMath::RoundToInt32(Norm / 90.f) % 2) == 1;
	const float CS = USimRootSubsystem::GridCellSize;
	return FVector2D(
		(bSwapAxes ? CellsY : CellsX) * CS * 0.5f,
		(bSwapAxes ? CellsX : CellsY) * CS * 0.5f);
}

bool UBuildingSubsystem::IsFootprintFree(FVector2D Position, FIntPoint FootprintCells, float Rotation, int32 IgnoreId) const
{
	const FVector2D HalfExtent = GetFootprintHalfExtent(FootprintCells, Rotation);
	const FVector2D Min = Position - HalfExtent;
	const FVector2D Max = Position + HalfExtent;

	// Linear scan: every footprint is an axis-aligned box on a shared lattice,
	// so AABB overlap is exact per-cell occupancy (touching edges are allowed).
	// The spatial hash only knows center cells, so it cannot answer region
	// queries directly; skeleton-scale building counts make the scan cheap.
	for (const FBuildingInstance& B : Buildings)
	{
		if (B.Id == IgnoreId) continue;

		FIntPoint OtherCells(1, 1);
		if (const UBuildingDataAsset* OtherDef = FindDefinition(B.Type))
		{
			OtherCells = OtherDef->FootprintCells;
		}
		const FVector2D OtherHalf = GetFootprintHalfExtent(OtherCells, B.Rotation);
		const FVector2D OtherMin = B.Position - OtherHalf;
		const FVector2D OtherMax = B.Position + OtherHalf;

		if (Min.X < OtherMax.X && Max.X > OtherMin.X &&
			Min.Y < OtherMax.Y && Max.Y > OtherMin.Y)
		{
			return false;
		}
	}
	return true;
}

FVector2D UBuildingSubsystem::ComputePortWorld(const FBuildingInstance& B, bool bInput) const
{
	FIntPoint Cells(1, 1);
	FVector2D OverrideLocal = UnsetPortLocal;
	if (const UBuildingDataAsset* Def = FindDefinition(B.Type))
	{
		Cells = Def->FootprintCells;
		OverrideLocal = bInput ? Def->InputPortLocal : Def->OutputPortLocal;
	}

	// Local offset in world units relative to the footprint center, BEFORE
	// rotation. GetFootprintHalfExtent is called with rotation 0 on purpose:
	// we need the unrotated half extent; the offset itself is rotated below.
	FVector2D LocalOffset;
	if (OverrideLocal != UnsetPortLocal)
	{
		LocalOffset = OverrideLocal * USimRootSubsystem::GridCellSize;
	}
	else
	{
		const float HalfX = GetFootprintHalfExtent(Cells, 0.f).X;
		LocalOffset = bInput ? FVector2D(-HalfX, 0.f) : FVector2D(HalfX, 0.f);
	}
	return B.Position + RotateOffsetByYaw(LocalOffset, B.Rotation);
}

FVector2D UBuildingSubsystem::GetInputPortWorld(int32 Id) const
{
	const FBuildingInstance* B = Find(Id);
	return B ? ComputePortWorld(*B, true) : FVector2D::ZeroVector;
}

FVector2D UBuildingSubsystem::GetOutputPortWorld(int32 Id) const
{
	const FBuildingInstance* B = Find(Id);
	return B ? ComputePortWorld(*B, false) : FVector2D::ZeroVector;
}

void UBuildingSubsystem::QueryRadius(FVector2D Center, float Radius, TArray<int32>& OutIds) const
{
	OutIds.Reset();
	const int32 Reach = FMath::CeilToInt(Radius / SpatialCellSize);
	const FIntPoint OriginCell(Center.X / SpatialCellSize, Center.Y / SpatialCellSize);

	for (int32 dy = -Reach; dy <= Reach; ++dy)
	{
		for (int32 dx = -Reach; dx <= Reach; ++dx)
		{
			const FIntPoint Cell = OriginCell + FIntPoint(dx, dy);
			if (const TArray<int32>* Bucket = SpatialGrid.Find(Cell))
			{
				OutIds.Append(*Bucket);
			}
		}
	}
}

void UBuildingSubsystem::RebuildIndex()
{
	BuildingIndexMap.Reset();
	for (int32 i = 0; i < Buildings.Num(); ++i)
	{
		BuildingIndexMap.Add(Buildings[i].Id, i);

		const FIntPoint Cell(Buildings[i].Position.X / SpatialCellSize, Buildings[i].Position.Y / SpatialCellSize);
		SpatialGrid.FindOrAdd(Cell).Add(Buildings[i].Id);
	}
}

void UBuildingSubsystem::GatherSaveData(TArray<FBuildingSaveData>& OutBuildings, TArray<FLink>& OutLinks) const
{
	OutBuildings.Reset(Buildings.Num());
	for (const FBuildingInstance& B : Buildings)
	{
		FBuildingSaveData& S = OutBuildings.AddDefaulted_GetRef();
		S.Type      = B.Type;
		S.RecipeId  = B.RecipeId;
		S.Position  = B.Position;
		S.Rotation  = B.Rotation;
		S.Progress  = B.Progress;
		S.bCrafting = B.bCrafting;
		S.Buffer    = B.Buffer;
		S.bCountsTowardMilestones = B.bCountsTowardMilestones;
	}

	if (const ULogisticsSubsystem* Log = GetGameInstance()->GetSubsystem<ULogisticsSubsystem>())
	{
		OutLinks = Log->GetLinks();
	}
}

void UBuildingSubsystem::LoadFromSaveData(const TArray<FBuildingSaveData>& InBuildings, const TArray<FLink>& InLinks)
{
	ClearAll();

	Buildings.Reset(InBuildings.Num());
	for (const FBuildingSaveData& S : InBuildings)
	{
		FBuildingInstance& B = Buildings.AddDefaulted_GetRef();
		B.Id       = NextId++;
		B.Type     = S.Type;
		B.RecipeId = S.RecipeId;
		B.Position = S.Position;
		B.Rotation = S.Rotation;
		B.Progress  = S.Progress;
		B.bCrafting = S.bCrafting;
		B.Buffer    = S.Buffer;
		B.bCountsTowardMilestones = S.bCountsTowardMilestones;

		if (const UBuildingDataAsset* Def = FindDefinition(B.Type))
		{
			B.Radius = Def->Radius;
		}
	}

	RebuildIndex();

	if (ULogisticsSubsystem* Log = GetGameInstance()->GetSubsystem<ULogisticsSubsystem>())
	{
		Log->RestoreLinks(InLinks);
	}

	++DataVersion;
}

void UBuildingSubsystem::ClearAll()
{
	Buildings.Reset();
	BuildingIndexMap.Reset();
	SpatialGrid.Reset();
	NextId = 0;

	++DataVersion;
}
