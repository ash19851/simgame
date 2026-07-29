#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ABeltRenderer.generated.h"

class UInstancedStaticMeshComponent;
class UBuildingSubsystem;
class ULogisticsSubsystem;
class USimRootSubsystem;

/**
 * Renders every item on every belt as an instanced mesh.
 *
 * Strategy: one InstancedStaticMeshComponent per item tag. Each frame we walk
 * the logistics subsystem, map every belt item into world space using the
 * belt's From/To building positions, and rebuild the instance transforms.
 *
 * Because all items of a given type share a single ISM, we render tens of
 * thousands of items in essentially one draw call per type — this is the only
 * sane way to visualize belt flow at factory scale.
 *
 * The mesh defaults to a small cube; for a real game you'd swap to an item-
 * specific mesh per tag. This actor is presentation-only — it never writes
 * back into the simulation.
 */
UCLASS()
class ABeltRenderer : public AActor
{
	GENERATED_BODY()

public:
	ABeltRenderer();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	/** Returns (or lazily creates) the ISM for a given item tag (by name). */
	UInstancedStaticMeshComponent* GetISMFor(FName ItemTagName);

	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;
	UPROPERTY(Transient) ULogisticsSubsystem* Logistics = nullptr;

	/** ISMs keyed by the item tag's represented FGameplayTag's runtime name. */
	UPROPERTY(Transient) TMap<FName, UInstancedStaticMeshComponent*> IsmsByItem;

	/** Shared cube mesh used for every item type in this skeleton. */
	UPROPERTY(Transient) UStaticMesh* DefaultMesh = nullptr;
};
