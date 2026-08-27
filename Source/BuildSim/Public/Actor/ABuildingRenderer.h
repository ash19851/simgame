#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameplayTagContainer.h"
#include "ABuildingRenderer.generated.h"

class UInstancedStaticMeshComponent;
class UBuildingSubsystem;
class USimRootSubsystem;
class UProgressionSubsystem;

/**
 * Renders all buildings as instanced meshes, one ISM per building type.
 *
 * Like ABeltRenderer but for buildings: we mirror the building instances
 * from the sim into ISM transforms. Buildings don't move once placed, so we
 * only rebuild when the sim's DataVersion changes (not the raw count — a
 * load that keeps the count identical must still refresh content).
 *
 * Instance transforms carry the building's yaw and are scaled to its
 * footprint (FootprintCells * GridCellSize); belt nodes render flattened.
 *
 * The mesh is shape-coded per type so the player can tell a miner from a
 * factory from a splitter at a glance.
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

	//~ Progression notifications (on-screen milestone / victory messages)
	UFUNCTION() void HandleMilestoneCompleted(FGameplayTag MilestoneTag, FText DisplayName);
	UFUNCTION() void HandleVictory();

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

	/** Cached data version; instances rebuild when Buildings' version changes. */
	UPROPERTY(Transient) int32 LastDataVersion = INDEX_NONE;

	/** Picks the shape mesh for a given building tag. */
	UStaticMesh* MeshFor(FGameplayTag Type) const;

	UInstancedStaticMeshComponent* GetIsmFor(FGameplayTag Type);
};
