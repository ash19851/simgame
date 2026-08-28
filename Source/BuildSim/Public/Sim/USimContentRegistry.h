#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameplayTagContainer.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/Data/UMilestoneDataAsset.h"
#include "USimContentRegistry.generated.h"

/**
 * Roots synthetic (programmatically-created) DataAssets so the garbage
 * collector cannot collect them.
 *
 * Background: NewObject<UBuildingDataAsset>(GetTransientPackage(), ...) creates
 * a transient UObject with no UPROPERTY strong reference from any root set
 * member. UE's GC only follows UPROPERTY references on UCLASS instances, so a
 * bare TObjectPtr in a .cpp file scope does NOT root the object — it gets
 * collected at the next GC pass, leaving dangling pointers that crash the sim
 * on the next tick.
 *
 * This singleton solves it by being a UCLASS with UPROPERTY TArray fields.
 * As long as the registry itself is rooted (held by a subsystem / root set),
 * every asset in its arrays is reachable from the root set and survives GC.
 *
 * It is also the natural home for a future "load all /Game/ DataAssets on
 * startup" path, replacing the synthetic-def test path with real content.
 */
UCLASS()
class USimContentRegistry : public UObject
{
	GENERATED_BODY()

public:
	/** Returns the global registry, creating it on first call. */
	static USimContentRegistry* Get();

	/** Adds a building def. Stored under a strong UPROPERTY reference. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	void RegisterBuilding(UBuildingDataAsset* Def);

	/** Adds a recipe def. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	void RegisterRecipe(URecipeDataAsset* Def);

	/** Adds a milestone def (GC rooting here; tracking lives in UProgressionSubsystem). */
	UFUNCTION(BlueprintCallable, Category = Sim)
	void RegisterMilestone(UMilestoneDataAsset* Def);

	/**
	 * Ensures the skeleton's synthetic defaults (miner/belt/factory/splitter/
	 * sink + smelt recipe) are registered with both this registry (for GC
	 * rooting) AND the given building subsystem (for placement lookup).
	 *
	 * Idempotent: checks the subsystem, not the registry, so it re-registers
	 * correctly across PIE restarts (the registry survives, the subsystem
	 * does not). Call from any entry point that needs placement to work:
	 * sim.test, sim.test2, sim.play.
	 */
	void EnsureSyntheticDefaults(class UBuildingSubsystem* Buildings);

	/** All registered building defs, indexed by tag. */
	const TMap<FGameplayTag, TObjectPtr<UBuildingDataAsset>>& GetBuildings() const { return BuildingDefs; }

	/** All registered recipe defs, indexed by tag. */
	const TMap<FGameplayTag, TObjectPtr<URecipeDataAsset>>& GetRecipes() const { return RecipeDefs; }

	/** All registered milestone defs, indexed by tag. */
	const TMap<FGameplayTag, TObjectPtr<UMilestoneDataAsset>>& GetMilestones() const { return MilestoneDefs; }

	/** Chinese display name for an item tag (UI-facing; falls back to the
	 *  tag's last segment for unknown tags). */
	static FString GetItemDisplayName(FGameplayTag ItemTag);

private:
	UPROPERTY() TMap<FGameplayTag, TObjectPtr<UBuildingDataAsset>> BuildingDefs;
	UPROPERTY() TMap<FGameplayTag, TObjectPtr<URecipeDataAsset>>  RecipeDefs;
	UPROPERTY() TMap<FGameplayTag, TObjectPtr<UMilestoneDataAsset>> MilestoneDefs;

	/** The singleton instance, kept alive for the process lifetime. */
	static TObjectPtr<USimContentRegistry> Instance;
};
