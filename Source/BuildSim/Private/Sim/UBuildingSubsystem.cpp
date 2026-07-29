#include "Sim/UBuildingSubsystem.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/ULogisticsSubsystem.h"

#include "AssetRegistry/AssetRegistryModule.h"
#include "Engine/AssetManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogBuildings, Log, All);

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

	if (!IsLocationFree(Position, Def->Radius))
	{
		UE_LOG(LogBuildings, Verbose, TEXT("Place: location occupied for %s"), *Type.ToString());
		return INDEX_NONE;
	}

	FBuildingInstance B;
	B.Id       = NextId++;
	B.Type     = Type;
	B.Position = Position;
	B.Rotation = Rotation;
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
	const FIntPoint Cell(Position.X / GridCellSize, Position.Y / GridCellSize);
	SpatialGrid.FindOrAdd(Cell).Add(Buildings[NewIdx].Id);

	UE_LOG(LogBuildings, Log, TEXT("Placed building %d (%s) at (%.0f, %.0f)"),
		Buildings[NewIdx].Id, *Type.ToString(), Position.X, Position.Y);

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
	const FIntPoint Cell(Buildings[Idx].Position.X / GridCellSize, Buildings[Idx].Position.Y / GridCellSize);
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

bool UBuildingSubsystem::IsLocationFree(FVector2D Position, float Radius, int32 IgnoreId) const
{
	TArray<int32> Nearby;
	QueryRadius(Position, Radius + 1.f, Nearby);
	for (int32 Other : Nearby)
	{
		if (Other == IgnoreId) continue;
		if (const FBuildingInstance* B = Find(Other))
		{
			const float Dist = FVector2D::Distance(Position, B->Position);
			if (Dist < (Radius + B->Radius))
			{
				return false;
			}
		}
	}
	return true;
}

void UBuildingSubsystem::QueryRadius(FVector2D Center, float Radius, TArray<int32>& OutIds) const
{
	OutIds.Reset();
	const int32 Reach = FMath::CeilToInt(Radius / GridCellSize);
	const FIntPoint OriginCell(Center.X / GridCellSize, Center.Y / GridCellSize);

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

		const FIntPoint Cell(Buildings[i].Position.X / GridCellSize, Buildings[i].Position.Y / GridCellSize);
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
		B.Progress = S.Progress;
		B.bCrafting = S.bCrafting;
		B.Buffer    = S.Buffer;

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
}

void UBuildingSubsystem::ClearAll()
{
	Buildings.Reset();
	BuildingIndexMap.Reset();
	SpatialGrid.Reset();
	NextId = 0;
}
