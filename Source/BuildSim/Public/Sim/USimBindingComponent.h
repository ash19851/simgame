#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Sim/SimTypes.h"
#include "USimBindingComponent.generated.h"

class USimRootSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBindingUpdated, USimBindingComponent*, Component, int32, Id);

/**
 * Bridge between a sim building and its visual Actor.
 *
 * The Actor does NOT own gameplay state. On BeginPlay it registers its int32
 * with the sim and then just renders whatever the sim says. On each sim tick
 * the binding pulls fresh state and drives visuals (location, mesh, optional
 * progress). This is the only legitimate path from sim -> Actor.
 */
UCLASS(ClassGroup = Sim, meta = (BlueprintSpawnableComponent))
class USimBindingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USimBindingComponent();

	/** The building this Actor represents. Set before the sim starts ticking. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Sim, meta = (ExposeOnSpawn = true))
	int32 BoundId = INDEX_NONE;

	UPROPERTY(BlueprintAssignable, Category = Sim)
	FOnBindingUpdated OnUpdated;

	/** Pulls current state from the sim. Call from the owning Actor's Tick. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	void SyncFromSim();

protected:
	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
};
