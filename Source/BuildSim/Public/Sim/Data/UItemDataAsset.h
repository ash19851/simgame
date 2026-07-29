#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameplayTagContainer.h"
#include "UItemDataAsset.generated.h"

/**
 * Static definition of an item/resource.
 * Designers create one of these per item in the Content Browser; the sim looks
 * them up by tag at runtime. No C++ recompile needed to add items.
 */
UCLASS(BlueprintType, Const, Category = Sim)
class UItemDataAsset : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UItemDataAsset();

	/** Display name shown in UI. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Item)
	FText DisplayName;

	/** The tag that uniquely identifies this item (e.g. Item.Ore.Iron). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Item, meta = (Categories = "Item"))
	FGameplayTag ItemTag;

	/** Fluids use a different logistics path than solid items. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Item)
	uint8 bIsFluid : 1;

	/** Stack size per inventory slot; belts use this for density. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = Item, meta = (ClampMin = "1"))
	int32 MaxStack = 100;

#if WITH_EDITOR
	virtual void PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
};
