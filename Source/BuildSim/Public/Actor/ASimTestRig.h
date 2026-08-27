#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ASimTestRig.generated.h"

class USimRootSubsystem;

/**
 * Self-contained test harness. Place one in a level, press Play, then either
 *     - type `sim.test` in the console, or
 *     - call RunTest() from Blueprint
 * It builds a Miner -> Belt -> Factory line so you can watch production flow
 * and confirm the scheduler/subsystems are healthy.
 */
UCLASS()
class ASimTestRig : public AActor
{
	GENERATED_BODY()

public:
	ASimTestRig();

	/** Builds a 3-node demo: Miner -> Belt -> Factory producing Ingots. */
	UFUNCTION(BlueprintCallable, Category = "Sim|Test")
	void RunTest();

	/** Builds a continuous-flow demo: Miner -> long belt chain -> Sink.
	 *  Sink has effectively infinite buffer, so items keep flowing and never
	 *  back up — useful for visually verifying belt motion. */
	UFUNCTION(BlueprintCallable, Category = "Sim|Test")
	void RunFlowTest();

	/** Builds a multi-material demo: Iron Miner + Copper Miner -> two
	 *  smelters -> gear factory (iron + copper ingot inputs) -> Sink.
	 *  Shows recipe assignment (SetRecipe) and the reserved-input rule. */
	UFUNCTION(BlueprintCallable, Category = "Sim|Test")
	void RunMultiMatTest();

	/** Builds the full phase-9 parts chain: ores -> ingots -> plates/screws/
	 *  wire/gears -> circuit boards -> controllers -> Sink. The sink is
	 *  milestone-isolated (bCountsTowardMilestones=false), so the run never
	 *  advances progression. */
	UFUNCTION(BlueprintCallable, Category = "Sim|Test")
	void RunFullChainTest();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
};
