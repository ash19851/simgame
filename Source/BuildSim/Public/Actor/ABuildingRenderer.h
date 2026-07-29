#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "ABuildingRenderer.generated.h"

class UInstancedStaticMeshComponent;
class UBuildingSubsystem;
class USimRootSubsystem;

/**
 * Renders all buildings as instanced meshes, one ISM per building type.
 *
 * Like ABeltRenderer but for buildings: each tick we mirror the building
 * instances from the sim into ISM transforms. Buildings don't move once
 * placed, so we only rebuild when the count changes — but for the skeleton
 * we just rebuild every tick (cheap at this scale).
 *
 * The mesh is color-coded per type using per-instance custom data so the
 * player can tell a miner from a factory from a splitter at a glance.
 */
UCLASS()
class ABuildingRenderer : public AActor
{
	GENERATED_BODY()

public:
	ABuildingRenderer();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;

	UPROPERTY(Transient) TMap<FGameplayTag, UInstancedStaticMeshComponent*> IsmByType;

	// Per-type meshes so different building kinds are visually distinct by
	// shape (reliable across material setups, unlike material parameter names).
	UPROPERTY(Transient) UStaticMesh* MeshCube = nullptr;
	UPROPERTY(Transient) UStaticMesh* MeshSphere = nullptr;
	UPROPERTY(Transient) UStaticMesh* MeshCylinder = nullptr;
	UPROPERTY(Transient) UStaticMesh* MeshCone = nullptr;

	UPROPERTY(Transient) int32 LastSeenBuildingCount = INDEX_NONE;

	/** Picks the shape mesh for a given building tag. */
	UStaticMesh* MeshFor(FGameplayTag Type) const;

	UInstancedStaticMeshComponent* GetIsmFor(FGameplayTag Type);
};
