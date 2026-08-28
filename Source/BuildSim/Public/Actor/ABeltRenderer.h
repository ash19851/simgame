#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ABeltRenderer.generated.h"

class UInstancedStaticMeshComponent;
class UBuildingSubsystem;
class ULogisticsSubsystem;
class USimRootSubsystem;

/**
 * Renders every belt and every item on every belt as instanced meshes.
 *
 * Belt bodies: one shared InstancedStaticMeshComponent holds one stretched
 * cube per Path segment (long = segment length, rotated along the segment).
 * Bodies are rebuilt only when the logistics link set changes, detected via
 * ULogisticsSubsystem::GetLinksVersion().
 *
 * Items: one InstancedStaticMeshComponent per item tag. Each frame we walk
 * the logistics subsystem and map every item to world space via
 * EvalBeltPosition — the sim's single distance->world mapping — then rebuild
 * the instance transforms. Item visual size equals BeltItemSize so on-screen
 * spacing matches the simulated gap exactly.
 *
 * Because all items of a given type share a single ISM, we render tens of
 * thousands of items in essentially one draw call per type. The mesh is the
 * engine cube in this skeleton; swap per-tag meshes in a real game. This
 * actor is presentation-only — it never writes back into the simulation.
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

	/** Returns (or lazily creates) the shared belt-body ISM. */
	UInstancedStaticMeshComponent* EnsureBeltBodyISM();

	/** Rebuilds belt-body instances from every belt's current Path. */
	void RebuildBeltBodies();

	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
	UPROPERTY(Transient) ULogisticsSubsystem* Logistics = nullptr;

	/** ISMs keyed by the item tag's represented FGameplayTag's runtime name. */
	UPROPERTY(Transient) TMap<FName, UInstancedStaticMeshComponent*> IsmsByItem;

	/** Single ISM for all belt-body segments (shared cube mesh). */
	UPROPERTY(Transient) UInstancedStaticMeshComponent* BeltBodyISM = nullptr;

	/** Cached link-set version; belt bodies rebuild when it changes. */
	int32 LastLinksVersion = INDEX_NONE;

	/** Shared cube mesh used for bodies and items in this skeleton. */
	UPROPERTY(Transient) UStaticMesh* DefaultMesh = nullptr;

	/** Flat quad mesh for belt-item icon sprites (faces +Z). */
	UPROPERTY(Transient) UStaticMesh* PlaneMesh = nullptr;
};
