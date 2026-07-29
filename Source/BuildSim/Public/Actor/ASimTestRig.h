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

protected:
	virtual void BeginPlay() override;

	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
};
