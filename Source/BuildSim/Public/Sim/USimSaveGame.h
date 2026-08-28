#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "Sim/SimTypes.h"
#include "USimSaveGame.generated.h"

/**
 * Save container. The sim layer is pure data, so saving is a struct copy —
 * no Actor references, no UObjects serialized by hand. This is the payoff of
 * the simulation/presentation split: a 10k-building city saves in one shot.
 */
UCLASS()
class USimSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	USimSaveGame();

	UPROPERTY(SaveGame) float SimTime = 0.f;
	UPROPERTY(SaveGame) float Speed = 1.f;
	UPROPERTY(SaveGame) TArray<FBuildingSaveData> Buildings;
	UPROPERTY(SaveGame) TArray<FLink> Links;
	UPROPERTY(SaveGame) TArray<FBeltSaveData> Belts;

	//~ Resource economy (phase 16). 0 on legacy saves -> seeded with the
	//~ starting balance on load.
	UPROPERTY(SaveGame) int32 CurrencyBalance = 0;

	//~ Progression (milestones unlock sets are recomputed from these on load)
	UPROPERTY(SaveGame) TArray<FGameplayTag> CompletedMilestones;
	UPROPERTY(SaveGame) bool bUnlockedAll = false;
};
