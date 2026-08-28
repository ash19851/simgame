#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Sim/UOreFieldSubsystem.h"
#include "AMapBootstrap.generated.h"

/** One ore blob in the map's layout (a round patch of grid cells). */
USTRUCT(BlueprintType)
struct FOreClusterDesc
{
	GENERATED_BODY()

	/** Which ore this cluster grounds. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Ore)
	EOreType Type = EOreType::None;

	/** Cluster center in grid cells (world position = cell * 128uu). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Ore)
	FIntPoint CenterCell = FIntPoint::ZeroValue;

	/** Blob radius in cells. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Ore)
	int32 Radius = 2;
};

/**
 * Map-owned ore layout (phase 22 formal map).
 *
 * Placed in SimMain.umap by Content/Python/make_sim_map.py; its cluster array
 * REPLACES the code default in UOreFieldSubsystem::EnsureGenerated (first
 * paint wins, so array order matters exactly like the code table). Worlds
 * without a bootstrap keep using the code table — test rigs stay mapless.
 */
UCLASS()
class AMapBootstrap : public AActor
{
	GENERATED_BODY()

public:
	AMapBootstrap();

	/** Ore layout painted into UOreFieldSubsystem (mirrors the code default). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Ore")
	TArray<FOreClusterDesc> OreClusters;
};
