#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "Sim/SimTypes.h"  // FItemStack
#include "URecipeDataAsset.generated.h"

/** A single craft result plus the tag that identifies the recipe. */
USTRUCT(BlueprintType)
struct FRecipeOutput
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Recipe)
	FGameplayTag Item;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Recipe, meta = (ClampMin = "1"))
	int32 Count = 1;
};

/**
 * A production recipe consumed by factory-type buildings.
 * Duration is in sim-seconds (independent of render fps), which is what keeps
 * the simulation deterministic across pause/speed-up.
 */
UCLASS(BlueprintType, Const, Category = Sim)
class URecipeDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	URecipeDataAsset();

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Recipe, meta = (Categories = "Recipe"))
	FGameplayTag RecipeTag;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Recipe)
	FText DisplayName;

	/** Required inputs consumed each cycle. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Recipe)
	TArray<FItemStack> Inputs;

	/** Produced outputs each cycle. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Recipe)
	TArray<FRecipeOutput> Outputs;

	/** Cycle length in sim-seconds. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Recipe, meta = (ClampMin = "0.01"))
	float Duration = 1.f;

	/** Returns true if this recipe could run with the given buffer. */
	bool CanStart(const TMap<FGameplayTag, int32>& Buffer) const;

	/** Consumes inputs from the buffer. Assumes CanStart returned true. */
	void ConsumeInputs(TMap<FGameplayTag, int32>& Buffer) const;
};
