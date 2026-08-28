#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Tickable.h"
#include "USimRootSubsystem.generated.h"

class UBuildingSubsystem;
class UEconomySubsystem;
class ULogisticsSubsystem;
class UProgressionSubsystem;
class UCurrencySubsystem;
class UOreFieldSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSimSpeedChanged, float, NewSpeed);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSimTicked);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSimPausedChanged);

/**
 * The heartbeat of the simulation.
 *
 * Owns the fixed-timestep scheduler. Every subsystem advances by the same
 * discrete SimDt regardless of render fps. This is what makes the simulation:
 *   - deterministic across 1x/2x/5x speed (speed = more ticks per frame)
 *   - stable on slow machines (no spiral-of-death thanks to the clamp)
 *   - reproducible from save (we can re-step from any snapshot)
 *
 * Lives on the GameInstance so it survives map transitions and is the natural
 * owner of cross-world state for a level-based game.
 */
UCLASS(BlueprintType)
class USimRootSubsystem : public UGameInstanceSubsystem, public FTickableGameObject
{
	GENERATED_BODY()

public:
	//~ UGameInstanceSubsystem
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	//~

	//~ FTickableGameObject
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override { RETURN_QUICK_DECLARE_CYCLE_STAT(USimRootSubsystem, STATGROUP_Tickables); }
	virtual ETickableTickType GetTickableTickType() const override { return ETickableTickType::Conditional; }
	virtual bool IsTickable() const override { return bIsTicking; }
	virtual bool IsTickableWhenPaused() const override { return true; }
	virtual bool IsTickableInEditor() const override { return false; }
	//~

	//~ Accessors
	UFUNCTION(BlueprintPure, Category = Sim)
	UBuildingSubsystem* GetBuildings() const { return Buildings; }

	UFUNCTION(BlueprintPure, Category = Sim)
	UEconomySubsystem* GetEconomy() const { return Economy; }

	UFUNCTION(BlueprintPure, Category = Sim)
	ULogisticsSubsystem* GetLogistics() const { return Logistics; }

	UFUNCTION(BlueprintPure, Category = Sim)
	UProgressionSubsystem* GetProgression() const { return Progression; }

	UFUNCTION(BlueprintPure, Category = Sim)
	UCurrencySubsystem* GetCurrency() const { return Currency; }

	UFUNCTION(BlueprintPure, Category = Sim)
	UOreFieldSubsystem* GetOreField() const { return OreField; }

	UFUNCTION(BlueprintPure, Category = Sim)
	static USimRootSubsystem* Get(const UObject* WorldContext);

	/** Advances the simulation by one SimDt. Useful for debugging/testing. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	void StepOnce();

	/** Advances the simulation by the given sim-seconds, in fixed steps. */
	UFUNCTION(BlueprintCallable, Category = Sim, meta = (AdvancedDisplay = "bFireEvents"))
	void AdvanceBy(float SimSeconds, bool bFireEvents = true);

	//~ Speed & pause
	UFUNCTION(BlueprintCallable, Category = Sim) void SetPaused(bool bInPaused);
	UFUNCTION(BlueprintCallable, Category = Sim) void SetSpeed(float NewSpeed);
	UFUNCTION(BlueprintPure, Category = Sim) bool IsPaused() const { return bPaused; }
	UFUNCTION(BlueprintPure, Category = Sim) float GetSpeed() const { return Speed; }
	UFUNCTION(BlueprintPure, Category = Sim) float GetSimTime() const { return SimTime; }

	UPROPERTY(BlueprintAssignable, Category = Sim) FOnSimSpeedChanged OnSpeedChanged;
	UPROPERTY(BlueprintAssignable, Category = Sim) FOnSimPausedChanged OnPausedChanged;
	UPROPERTY(BlueprintAssignable, Category = Sim) FOnSimTicked     OnTicked;

	static constexpr float SimTickRate = 10.f;          // 10 sim-ticks per sim-second
	static constexpr float SimDt = 1.f / SimTickRate;   // 0.1s per step
	static constexpr int32  MaxStepsPerFrame = 32;      // anti spiral-of-death clamp

	/** World grid cell size every building footprint snaps to (in uu). */
	static constexpr float GridCellSize = 128.f;

protected:
	void StepSimulation(float Dt);

	UPROPERTY(Transient) UBuildingSubsystem*  Buildings = nullptr;
	UPROPERTY(Transient) UEconomySubsystem*  Economy = nullptr;
	UPROPERTY(Transient) ULogisticsSubsystem* Logistics = nullptr;
	UPROPERTY(Transient) UProgressionSubsystem* Progression = nullptr;
	UPROPERTY(Transient) UCurrencySubsystem* Currency = nullptr;
	UPROPERTY(Transient) UOreFieldSubsystem* OreField = nullptr;

private:
	// scheduler state
	float Accumulator = 0.f;
	float Speed = 1.f;
	bool  bPaused = false;
	bool  bIsTicking = false;
	bool  bInitialized = false;

	// total elapsed sim time (in sim-seconds); monotonic, drives recipes.
	float SimTime = 0.f;
};
