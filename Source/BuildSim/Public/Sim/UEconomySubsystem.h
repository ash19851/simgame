#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Sim/SimTypes.h"
#include "UEconomySubsystem.generated.h"

class UBuildingSubsystem;
class ULogisticsSubsystem;
class UBuildingDataAsset;
struct FBuildingInstance;

/**
 * Drives the production half of the economy: miners auto-harvest, factories
 * consume inputs and produce outputs over recipe time.
 *
 * Buffer model: every building holds a single combined buffer keyed by item
 * tag. Miners push into it; recipes pull from it; the logistics subsystem
 * moves items between buildings. Keeping buffers on the building (instead of
 * on the belt) keeps per-tick cost O(buildings), not O(items).
 */
UCLASS()
class UEconomySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/** Advances production for all buildings by Dt sim-seconds. */
	void Tick(float Dt);

	//~ Buffer helpers (used by Economy + Logistics)
	static int32  GetItemCount(const TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item);
	static bool   HasItems(const TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count);
	static void   AddItems(TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count, int32 CapacityPerItem);
	static bool   TryTake(TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count);

protected:
	void TickMiner(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def);
	void TickFactory(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def);

	/** Flush buffered output onto outgoing belts. Recipe inputs are kept for
	 *  the building's own next cycle (only discharged when no recipe is set). */
	void DischargeToBelts(FBuildingInstance& B, const UBuildingDataAsset* Def);

	UPROPERTY(Transient) UBuildingSubsystem*  Buildings = nullptr;
	UPROPERTY(Transient) ULogisticsSubsystem* Logistics = nullptr;
};
