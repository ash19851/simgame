#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "Sim/SimTypes.h"
#include "UProgressionSubsystem.generated.h"

class UMilestoneDataAsset;
class UBuildingSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnMilestoneCompleted, FGameplayTag, MilestoneTag, FText, DisplayName);

/** Fired once when the final (bIsFinalVictory) milestone completes. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnVictory);

/** Console/UI-facing snapshot of one milestone's progress (plain struct, no reflection). */
struct FMilestoneGoalStatus
{
	FGameplayTag Tag;
	FText DisplayName;
	/** Required deliveries (item + count), mirroring the def. */
	TArray<FItemStack> Requirements;
	/** Current delivered count per Requirements entry (same order). */
	TArray<int32> Delivered;
	bool bCompleted = false;
};

/**
 * Milestone + tech-unlock progression.
 *
 * Pure simulation-layer state, like Economy/Logistics: plain sets, no Actors.
 * Every sim-second it counts items delivered to sinks; when a milestone's
 * requirements are all met it completes, folds its unlock lists into the
 * unlocked sets, and broadcasts OnMilestoneCompleted (blueprint-bindable).
 * The final milestone re-broadcasts as the victory signal.
 *
 * 6a tracks only — placement/recipe gating enforcement lands in 6b; the
 * IsBuildingUnlocked/IsRecipeUnlocked API is already in place for it.
 */
UCLASS()
class UProgressionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Advances milestone checking by Dt sim-seconds (called by USimRootSubsystem). */
	void Tick(float Dt);

	/** Adds a milestone definition. Duplicates (same tag) are ignored. */
	void RegisterMilestone(const UMilestoneDataAsset* Def);

	//~ Unlock queries (6b will enforce these at Place/SetRecipe time)
	bool IsBuildingUnlocked(FGameplayTag BuildingTag) const;
	bool IsRecipeUnlocked(FGameplayTag RecipeTag) const;

	/** Debug/cheat: everything becomes unlocked immediately. */
	void UnlockAll();
	bool IsUnlockAll() const { return bUnlockedAll; }

	/** Snapshot for sim.goals: every registered milestone + current progress. */
	void QueryGoals(TArray<FMilestoneGoalStatus>& Out) const;

	/** Completed milestone tags (for save). */
	const TSet<FGameplayTag>& GetCompletedMilestones() const { return CompletedMilestones; }

	/** Restores completion state from save; unlock sets are recomputed from
	 *  the completed milestones. No broadcasts on restore (no UI spam on load). */
	void RestoreFromSave(const TArray<FGameplayTag>& Completed, bool bInUnlockedAll);

	UPROPERTY(BlueprintAssignable, Category = Sim)
	FOnMilestoneCompleted OnMilestoneCompleted;

	/** Victory signal: fired once, when the final milestone completes. */
	UPROPERTY(BlueprintAssignable, Category = Sim)
	FOnVictory OnVictory;

protected:
	/** Counts delivered items across all Building.Sink buffers into Out. */
	void CountSinkDeliveries(TMap<FGameplayTag, int32>& Out) const;

	/** Applies one milestone's unlock lists to the unlocked sets. */
	void ApplyUnlocks(const UMilestoneDataAsset* Def);

	/** Resets unlocked sets to the hard-coded defaults + completed milestones' unions. */
	void RebuildUnlocks();

	/** Runs the completion check over every registered milestone. */
	void CheckMilestones();

	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;

	/** Registered milestone defs in registration order. */
	TArray<TObjectPtr<const UMilestoneDataAsset>> Milestones;

	TSet<FGameplayTag> CompletedMilestones;

	TSet<FGameplayTag> UnlockedBuildings;
	TSet<FGameplayTag> UnlockedRecipes;

	/** Cheat flag: all queries return true regardless of completed sets. */
	bool bUnlockedAll = false;

	/** Accumulated sim-seconds since the last milestone check. */
	float CheckTimer = 0.f;
};
