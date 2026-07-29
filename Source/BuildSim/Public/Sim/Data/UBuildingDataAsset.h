#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Sim/Data/URecipeDataAsset.h"  // for TSoftObjectPtr<URecipeDataAsset>
#include "UBuildingDataAsset.generated.h"

/**
 * Static definition of a building type (miner, factory, belt, etc.).
 * The gameplay tag is the single source of truth the sim uses to look it up.
 */
UCLASS(BlueprintType, Const, Category = Sim)
class UBuildingDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UBuildingDataAsset();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building)
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building, meta = (Categories = "Building"))
	FGameplayTag BuildingTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building, meta = (Categories = "Building"))
	FGameplayTag ContainerCategory;

	/** Footprint radius used by the spatial index and placement checks. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building, meta = (ClampMin = "1"))
	float Radius = 64.f;

	/** Mesh spawned for the visual representation. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building)
	TSoftObjectPtr<UStaticMesh> Mesh;

	//--------------------------------------------------------------------------
	// Miner-specific
	//--------------------------------------------------------------------------

	/** If set, this building passively produces this item every cycle. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Miner")
	FGameplayTag MinedItem;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Miner", meta = (ClampMin = "0"))
	int32 MinedPerCycle = 0;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Miner", meta = (ClampMin = "0.01"))
	float MineInterval = 1.f;

	//--------------------------------------------------------------------------
	// Factory-specific
	//--------------------------------------------------------------------------

	/**
	 * If non-empty, the player can pick from these recipes at runtime.
	 * Hard references (TObjectPtr) rather than soft: skeleton-stage content is
	 * always in memory, and hard refs let transient/synthetic DataAssets work
	 * without a valid soft-object path. Switch to TSoftObjectPtr once recipes
	 * are authored as real /Game/ assets and async load is desired.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Factory")
	TArray<TObjectPtr<URecipeDataAsset>> Recipes;

	/** If true, the first recipe (if any) is auto-assigned on placement. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Factory")
	uint8 bAutoAssignFirstRecipe : 1;

	/** True for belt segments (which act as logistics edges, not crafters). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Logistics")
	uint8 bIsBelt : 1;

	/** True for splitter/merger buildings (1<->N routing nodes). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Logistics")
	uint8 bIsSplitter : 1;

	/** Internal buffer capacity per item tag. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Buffer", meta = (ClampMin = "1"))
	int32 BufferCapacityPerItem = 50;
};
