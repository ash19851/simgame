#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameplayTagContainer.h"
#include "UCurrencySubsystem.generated.h"

class UBuildingSubsystem;

/**
 * Player wallet (phase 16 resource economy).
 *
 * Money enters ONLY from sink accrual: TickFromSim (driven by
 * USimRootSubsystem::StepSimulation, same wiring as Economy/Logistics) diffs
 * every sink's buffer against the last snapshot and pays for positive deltas
 * only. Sinks are never consumed (milestone progress reads the live buffer),
 * so this is a zero-intrusion side ledger: load/demolish drops produce
 * negative deltas and are filtered, never refunded.
 *
 * Enforcement lives in the interaction layer (UPlacementComponent); the sim
 * layer (Place/Connect) stays permissive so the test rigs and dev commands
 * work for free. Spending therefore happens in UPlacementComponent via
 * CanAfford/TrySpend.
 */
UCLASS()
class UCurrencySubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	/** Wallet seed for new games and for legacy saves without a balance. */
	static constexpr int32 StartingMoney = 200;
	/** Price per grid cell of belt polyline. */
	static constexpr int32 BeltCellCost = 2;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = Sim)
	int32 GetBalance() const { return Balance; }

	UFUNCTION(BlueprintPure, Category = Sim)
	bool CanAfford(int32 Cost) const;

	UFUNCTION(BlueprintCallable, Category = Sim)
	bool TrySpend(int32 Cost);

	UFUNCTION(BlueprintCallable, Category = Sim)
	void AddMoney(int32 Amount);

	/** Direct set — used by save/load restore and the sim.setmoney cheat. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	void SetBalance(int32 NewBalance);

	/** Accrues money for items that piled into sinks since the last call. */
	void TickFromSim(float Dt);

	/** Drops the sink snapshot; called after a load so the freshly restored
	 *  buffers become the new baseline (no re-payment, no refund). */
	void ResetSinkSnapshot();

	/** Sell price per item (code table, v1; data assets deferred to v2).
	 *  Unknown tags sell for 1. */
	static int32 ItemValue(FGameplayTag Item);

	/** Placement cost per building type (code table, v1). Belts bill per
	 *  grid cell via BeltConnectCost instead. */
	static int32 BuildingCost(FGameplayTag Type);

	/** Belt connection cost: polyline length (output port -> waypoints ->
	 *  input port) divided by the grid cell size, rounded up to whole cells,
	 *  times BeltCellCost. Mirrors what ULogisticsSubsystem::Connect will
	 *  build (minus its 1uu degenerate-point dedupe, which never shortens a
	 *  belt by a whole cell). */
	static int32 BeltConnectCost(FVector2D FromPort, FVector2D ToPort, const TArray<FVector2D>& Waypoints);

private:
	/** v1 HUD: one permanent on-screen line, updated in place by fixed key. */
	void UpdateHud() const;

	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;

	int32 Balance = StartingMoney;

	/** Per-tag sink totals from the previous TickFromSim ("already paid"). */
	TMap<FGameplayTag, int32> SinkSnapshot;
};
