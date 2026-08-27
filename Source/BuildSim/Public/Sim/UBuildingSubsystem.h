#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Sim/SimTypes.h"
#include "UBuildingSubsystem.generated.h"

class UBuildingDataAsset;
class URecipeDataAsset;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBuildingPlaced, int32, Id, FGameplayTag, Type);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBuildingRemoved, int32, Id);

/**
 * Authoritative store of every building in the current game.
 *
 * Buildings are plain FBuildingInstance structs in a flat array — no Actors,
 * no UObjects, no per-entity Tick. This is the core "simulation != Actors"
 * rule of the framework: the sim owns truth, Actors only render.
 *
 * Spatial queries go through a lightweight uniform-grid hash (good enough for
 * the skeleton; swap for a quadtree once placement density warrants it).
 */
UCLASS()
class UBuildingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	//~ UGameInstanceSubsystem
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	//~

	/**
	 * Places a building of the given type. Position is snapped to the nearest
	 * grid point (footprint center aligned) and Rotation is quantized to the
	 * nearest of 0/90/180/270. Returns the new id, or INDEX_NONE if the
	 * footprint overlaps an existing building.
	 */
	UFUNCTION(BlueprintCallable, Category = Sim)
	int32 Place(FGameplayTag Type, FVector2D Position, float Rotation = 0.f);

	/** Removes a building (and, downstream, any links touching it). */
	UFUNCTION(BlueprintCallable, Category = Sim)
	bool Remove(int32 Id);

	/** Assigns a recipe to a factory building. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	bool SetRecipe(int32 Id, int32 RecipeIndex);

	/** Read access (const). Returns nullptr if invalid. */
	const FBuildingInstance* Find(int32 Id) const;
	FBuildingInstance*       FindMut(int32 Id);

	/** Snaps a world position to the nearest grid point (USimRootSubsystem::GridCellSize multiples). */
	static FVector2D SnapToGrid(FVector2D Position);

	/** Snaps a rotation to the nearest of 0/90/180/270 degrees (range [0,360)). */
	static float QuantizeRotation(float Rotation);

	/** Half extent (in world units) of a rotated footprint, for AABB occupancy tests. */
	static FVector2D GetFootprintHalfExtent(FIntPoint FootprintCells, float Rotation);

	/** Returns true if no existing building's footprint AABB overlaps this one (touching edges allowed). */
	bool IsFootprintFree(FVector2D Position, FIntPoint FootprintCells, float Rotation, int32 IgnoreId = INDEX_NONE) const;

	/**
	 * World-space input port of the building. Default rule: midpoint of the
	 * west footprint edge, rotated with the building's Rotation; a def can
	 * override via InputPortLocal. Returns ZeroVector for an invalid id.
	 */
	UFUNCTION(BlueprintPure, Category = Sim)
	FVector2D GetInputPortWorld(int32 Id) const;

	/**
	 * World-space output port of the building. Default rule: midpoint of the
	 * east footprint edge, rotated with the building's Rotation; a def can
	 * override via OutputPortLocal. Returns ZeroVector for an invalid id.
	 */
	UFUNCTION(BlueprintPure, Category = Sim)
	FVector2D GetOutputPortWorld(int32 Id) const;

	/** Queries buildings whose footprint overlaps the circle. */
	void QueryRadius(FVector2D Center, float Radius, TArray<int32>& OutIds) const;

	/** Whole-building iteration for subsystems that tick everything. */
	const TArray<FBuildingInstance>& GetAll() const { return Buildings; }
	TArray<FBuildingInstance>&       GetAllMut()    { return Buildings; }

	/** Looks up the static def for a tag, loading it from the asset registry if needed. */
	const UBuildingDataAsset* FindDefinition(FGameplayTag Type) const;

	/**
	 * Registers a programmatic definition that takes precedence over
	 * asset-registry lookups. Lets tests (and procedural content) inject
	 * building defs without authoring DataAsset files. Real content in /Game/
	 * should be authored as proper DataAssets and NOT use this path.
	 */
	void RegisterDefinition(const UBuildingDataAsset* Def);

	UFUNCTION(BlueprintPure, Category = Sim) int32 Count() const { return Buildings.Num(); }

	/**
	 * Monotonic version of the building data, bumped on Place/Remove/load/
	 * clear. Renderers compare it against their cached value instead of the
	 * raw count so content changes (e.g. load with equal counts) are seen.
	 */
	UFUNCTION(BlueprintPure, Category = Sim)
	int32 GetDataVersion() const { return DataVersion; }

	UPROPERTY(BlueprintAssignable, Category = Sim) FOnBuildingPlaced OnPlaced;
	UPROPERTY(BlueprintAssignable, Category = Sim) FOnBuildingRemoved OnRemoved;

	//~ Save/load (called by USimSaveGame / USimRootSubsystem)
	void GatherSaveData(TArray<FBuildingSaveData>& OutBuildings, TArray<FLink>& OutLinks) const;
	void LoadFromSaveData(const TArray<FBuildingSaveData>& InBuildings, const TArray<FLink>& InLinks);
	void ClearAll();

protected:
	/** Recomputes BuildingIndexMap from Buildings (used after load). */
	void RebuildIndex();

private:
	/** Shared port math for Get{Input,Output}PortWorld. */
	FVector2D ComputePortWorld(const FBuildingInstance& B, bool bInput) const;

	/** Bumped on every data mutation; see GetDataVersion. */
	int32 DataVersion = 0;

	TArray<FBuildingInstance> Buildings;
	TMap<int32, int32>       BuildingIndexMap;  // Id -> array index
	int32                    NextId = 0;

	// uniform grid for spatial queries: cell -> building ids (bucketed by
	// building center; unrelated to the placement grid, hence the name)
	TMap<FIntPoint, TArray<int32>> SpatialGrid;
	float SpatialCellSize = 256.f;

	mutable TMap<FGameplayTag, const UBuildingDataAsset*> DefCache;

	// Programmatic overrides, checked before the asset registry.
	// Lifetime is guaranteed by the caller rooting the asset (e.g. the test
	// rig holds them in static TObjectPtr roots).
	TMap<FGameplayTag, const UBuildingDataAsset*> SyntheticDefs;
};
