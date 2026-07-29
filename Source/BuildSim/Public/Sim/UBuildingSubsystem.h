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

	/** Places a building of the given type at Position. Returns its id. */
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

	/** Returns true if Position is free within the given radius. */
	bool IsLocationFree(FVector2D Position, float Radius, int32 IgnoreId = INDEX_NONE) const;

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
	TArray<FBuildingInstance> Buildings;
	TMap<int32, int32>       BuildingIndexMap;  // Id -> array index
	int32                    NextId = 0;

	// uniform grid for spatial queries: cell -> building ids
	TMap<FIntPoint, TArray<int32>> SpatialGrid;
	float GridCellSize = 256.f;

	mutable TMap<FGameplayTag, const UBuildingDataAsset*> DefCache;

	// Programmatic overrides, checked before the asset registry.
	// Lifetime is guaranteed by the caller rooting the asset (e.g. the test
	// rig holds them in static TObjectPtr roots).
	TMap<FGameplayTag, const UBuildingDataAsset*> SyntheticDefs;
};
