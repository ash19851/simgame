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

	/**
	 * Deprecated, kept for compatibility: the spatial index and picking still
	 * use this circumscribed-circle radius. Placement occupancy is decided by
	 * FootprintCells instead (grid-aligned AABB test).
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building, meta = (ClampMin = "1"))
	float Radius = 64.f;

	/** Footprint size in grid cells (USimRootSubsystem::GridCellSize per cell). Miner/Belt/Splitter = 1x1, Factory/Sink = 2x2. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building)
	FIntPoint FootprintCells = FIntPoint(1, 1);

	//--------------------------------------------------------------------------
	// Ports
	//--------------------------------------------------------------------------

	/**
	 * Optional input port override, in CELL units relative to the footprint
	 * center (e.g. (-0.5, 0) = west edge midpoint of a 1x1 footprint). The
	 * value is multiplied by USimRootSubsystem::GridCellSize, rotated with the
	 * building's Rotation (0/90/180/270) and added to Position to get the
	 * world port. Exactly (-1, -1) means "not set" -> the default rule
	 * applies (input = midpoint of the west footprint edge).
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building)
	FVector2D InputPortLocal = FVector2D(-1.f, -1.f);

	/**
	 * Optional output port override, same semantics as InputPortLocal.
	 * Default rule when unset (-1,-1): midpoint of the east footprint edge.
	 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Building)
	FVector2D OutputPortLocal = FVector2D(-1.f, -1.f);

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
