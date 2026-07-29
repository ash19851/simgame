// USimBindingComponent.h
// Binds a representation-layer Actor to one authoritative building instance.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Sim/SimTypes.h"
#include "USimBindingComponent.generated.h"

class UBuildingSubsystem;
class USimRootSubsystem;

/** Fired whenever the bound building's authoritative state changes. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSimBoundUpdated, const FBuildingInstance&, Building);

/**
 * USimBindingComponent
 *
 * Syncs one authoritative building instance (looked up by BoundId in the
 * UBuildingSubsystem) into this component's owning Actor. Subscribes to the
 * building subsystem's change event and re-broadcasts through OnUpdated so
 * renderers / gameplay code can react.
 */
UCLASS(BlueprintType, ClassGroup = "BuildSim", meta = (BlueprintSpawnableComponent), Category = "BuildSim")
class USimBindingComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	USimBindingComponent(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get());

	//~ UActorComponent interface
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	//~ End UActorComponent interface

	/** Bind this component to the authoritative building with the given id. */
	UFUNCTION(BlueprintCallable, Category = "BuildSim")
	void Bind(FBuildingId Id);

	/** Clear the current binding. */
	UFUNCTION(BlueprintCallable, Category = "BuildSim")
	void Unbind();

	/** The id this component is currently bound to (invalid if unbound). */
	UFUNCTION(BlueprintPure, Category = "BuildSim")
	FBuildingId GetBoundId() const { return BoundId; }

	/** Snapshot of the building we're bound to (read-only). */
	UFUNCTION(BlueprintPure, Category = "BuildSim")
	bool GetBoundBuilding(FBuildingInstance& OutBuilding) const;

	/** Fired when the bound building changes (added / mutated / removed). */
	UPROPERTY(BlueprintAssignable, Category = "BuildSim")
	FOnSimBoundUpdated OnUpdated;

protected:
	/** Handler for UBuildingSubsystem::OnBuildingChanged - re-broadcasts if ours. */
	UFUNCTION()
	void HandleBuildingChanged(const FBuildingInstance& Building);

	/** Cached building subsystem. */
	UPROPERTY(Transient)
	TObjectPtr<UBuildingSubsystem> BuildingSubsystem;

	/** The authoritative building id we sync from. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "BuildSim", meta = (ExposeOnSpawn = true))
	FBuildingId BoundId;
};
