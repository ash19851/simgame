#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "UOreFieldSubsystem.generated.h"

/** What a placement-grid cell grounds: nothing / iron patch / copper patch.
 *  Reflected so map-placed descriptors (FOreClusterDesc) can expose it. */
UENUM(BlueprintType)
enum class EOreType : uint8 { None, Iron, Copper };

/**
 * Static ore-field map over the placement grid (cell = world position / 128,
 * i.e. one USimRootSubsystem::GridCellSize square).
 *
 * Layout source: a map-placed AMapBootstrap's cluster array when the world
 * has one (the formal map owns its layout), otherwise the deterministic code
 * table below (no RNG; rigs and mapless worlds keep working). Generated
 * lazily on first query so subsystem init stays cheap.
 *
 * v1: ore is infinite. TODO: per-cell depletion/reserves once miners have a
 * reason to relocate.
 */
UCLASS()
class UOreFieldSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	/** Cell content; the first call generates the field (idempotent). */
	EOreType GetOreAt(FIntPoint Cell);

	/** Convenience wrapper over GetOreAt. */
	bool HasOreAt(FIntPoint Cell, EOreType Type);

	/** Patch cells per type, for renderers (generates on first call). */
	const TSet<FIntPoint>& GetIronCells();
	const TSet<FIntPoint>& GetCopperCells();

private:
	/** Paints a round blob of cells; first paint wins so rig-mandated cells
	 *  keep their type when a later blob overlaps them. */
	void AddBlob(EOreType Type, FIntPoint Center, int32 Radius);

	/** Builds the deterministic layout exactly once. */
	void EnsureGenerated();

	TSet<FIntPoint> IronCells;
	TSet<FIntPoint> CopperCells;
	bool bGenerated = false;
};
