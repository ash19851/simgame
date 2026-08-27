#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Sim/SimTypes.h"  // FItemStack
#include "UMilestoneDataAsset.generated.h"

/**
 * Static definition of a progression milestone (goal + rewards).
 *
 * A milestone completes when every Requirement item has been DELIVERED to
 * sinks (counted across all Building.Sink buffers). Completing it unlocks the
 * listed buildings/recipes for placement/selection (6b will enforce the gate;
 * 6a only tracks). The final milestone flags victory.
 */
UCLASS(BlueprintType, Const, Category = Sim)
class UMilestoneDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UMilestoneDataAsset();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone, meta = (Categories = "Milestone"))
	FGameplayTag MilestoneTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone)
	FText DisplayName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone)
	FText Description;

	/** Items that must be delivered to sinks (cumulative count across all sinks). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone)
	TArray<FItemStack> Requirements;

	/** Building tags unlocked (made placeable) when this milestone completes. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone)
	TArray<FGameplayTag> UnlockedBuildings;

	/** Recipe tags unlocked (made selectable) when this milestone completes. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone)
	TArray<FGameplayTag> UnlockedRecipes;

	/** True when completing this milestone ends the game in victory. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Milestone)
	bool bIsFinalVictory = false;
};
