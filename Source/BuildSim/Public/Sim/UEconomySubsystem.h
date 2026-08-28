#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Sim/SimTypes.h"
#include "UEconomySubsystem.generated.h"

class UBuildingSubsystem;
class ULogisticsSubsystem;
class UBuildingDataAsset;
class URecipeDataAsset;
struct FBuildingInstance;

/** Per-building bottleneck state, computed in-place each Economy tick and
 *  consumed by the hover info + sim.stats. */
enum class EBuildingWorkState : uint8
{
	Idle,     // 待机: no recipe / nothing happening
	Working,  // 工作中: actively crafting / mining / receiving
	Starved,  // 缺料: has a recipe but inputs can't fund the next cycle
	Full,     // 满料: output buffer capped, discharge blocked
};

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

	//~ Rate / bottleneck feedback (phase 18)

	/** Smoothed per-building rates in items per minute. Returns false when
	 *  there is no record: belts/splitters are excluded, and a building that
	 *  never produced or consumed anything reads as "no data". Rates are
	 *  deliberately NOT saved (volatile statistics; they re-estimate within
	 *  a few seconds of loaded gameplay). */
	bool GetBuildingRates(int32 Id, float& OutPerMin, float& InPerMin) const;

	/** Bottleneck state computed during the last Economy tick; Idle for
	 *  unknown buildings. */
	EBuildingWorkState GetBuildingWorkState(int32 Id) const;

	/** Chinese display text for a work state (single source for hover and
	 *  sim.stats). */
	static const TCHAR* WorkStateToText(EBuildingWorkState State);

	//~ Buffer helpers (used by Economy + Logistics)
	static int32  GetItemCount(const TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item);
	static bool   HasItems(const TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count);
	static void   AddItems(TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count, int32 CapacityPerItem);
	static bool   TryTake(TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count);

protected:
	/** Returns the number of items actually accepted into the buffer this
	 *  tick (AddItems clamps at capacity, so a full miner "produces" 0). */
	int32 TickMiner(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def);

	/** Consumed count (recipe inputs eaten at cycle start) and produced count
	 *  (recipe outputs accepted at cycle end) via the out params. */
	void TickFactory(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def, int32& OutConsumed, int32& OutProduced);

	/** Flush buffered output onto outgoing belts. Recipe inputs are kept for
	 *  the building's own next cycle (only discharged when no recipe is set). */
	void DischargeToBelts(FBuildingInstance& B, const UBuildingDataAsset* Def);

	/** EMA time constant (seconds). Dt here is always the fixed SimDt (0.1s)
	 *  from USimRootSubsystem::StepSimulation, but alpha = 1 - exp(-Dt/Tau)
	 *  is dt-agnostic, so the same constants hold if that ever changes. */
	static constexpr float RateTauSeconds = 5.f;
	/** Rates below this (items/s) read as zero in state checks. */
	static constexpr float TinyRate = 1e-3f;

	/** Per-building EMA accumulator + last computed bottleneck state. */
	struct FBuildingRateState
	{
		float OutPerSec = 0.f;     // smoothed production rate (items/s)
		float InPerSec = 0.f;      // smoothed consumption rate (items/s)
		bool  bHasSample = false;  // any non-zero flow ever recorded
		int32 LastSinkTotal = 0;   // sink-only: buffer total at previous tick
		EBuildingWorkState State = EBuildingWorkState::Idle;
	};

	/** Feeds this tick's raw item counts into the building's EMAs (zero
	 *  counts are fed too — they decay the EMA toward zero when idle). */
	void FeedRates(int32 Id, float OutCount, float InCount, float Dt);

	/** Bottleneck decision tree, evaluated right after the building's
	 *  production dispatch so bCrafting/CanStart reflect this tick. */
	EBuildingWorkState ComputeWorkState(const FBuildingInstance& B, const UBuildingDataAsset* Def, const FBuildingRateState& S) const;

	UPROPERTY(Transient) UBuildingSubsystem*  Buildings = nullptr;
	UPROPERTY(Transient) ULogisticsSubsystem* Logistics = nullptr;

	/** Keyed by building id; entries for demolished buildings linger until
	 *  the periodic compaction in Tick drops them. */
	TMap<int32, FBuildingRateState> RateTable;
};
