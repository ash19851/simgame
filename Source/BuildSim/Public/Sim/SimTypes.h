#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "SimTypes.generated.h"

// Stable handle into UBuildingSubsystem's building array.
// In the skeleton this is the array index, so it survives save/load intact.
// We use bare int32 (with INDEX_NONE as the invalid sentinel) rather than a
// typedef alias, because UHT can't reflect `using` aliases used in
// UPROPERTY/UFUNCTION signatures. Treat -1 as "no building".

/** Splitter routing mode. Merger is the same building run in reverse. */
UENUM(BlueprintType)
enum class ESplitterMode : uint8
{
	Splitter UMETA(DisplayName = "Splitter (1 in -> N out)"),
	Merger   UMETA(DisplayName = "Merger (N in -> 1 out)"),
};

/** How a Splitter picks among its outputs. Merger currently always uses
 *  priority-by-link-order (first link wins). */
UENUM(BlueprintType)
enum class ESplitterStrategy : uint8
{
	/** Output links take turns in order (A,B,A,B,...). */
	RoundRobin UMETA(DisplayName = "Round Robin"),
	/** Earlier links get items first; later links only get items when earlier ones are full. */
	Priority   UMETA(DisplayName = "Priority"),
	/** Per-output item-tag whitelist; items go to whichever matching output has room. */
	Filter     UMETA(DisplayName = "Filter"),
};

/** A stack of a single item type, used by recipes and buffers. */
USTRUCT(BlueprintType)
struct FItemStack
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Sim)
	FGameplayTag Item;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Sim, meta = (ClampMin = "0"))
	int32 Count = 0;
};

/** A directed connection (belt) between two buildings. */
USTRUCT(BlueprintType)
struct FLink
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Sim)
	int32 From = INDEX_NONE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Sim)
	int32 To = INDEX_NONE;
};

/** Savable snapshot of a building. */
USTRUCT(BlueprintType)
struct FBuildingSaveData
{
	GENERATED_BODY()

	UPROPERTY(SaveGame) FGameplayTag Type;
	UPROPERTY(SaveGame) int32 RecipeId = INDEX_NONE;
	UPROPERTY(SaveGame) FVector2D Position = FVector2D::ZeroVector;
	UPROPERTY(SaveGame) float Rotation = 0.f;
	UPROPERTY(SaveGame) float Progress = 0.f;
	UPROPERTY(SaveGame) bool bCrafting = false;
	UPROPERTY(SaveGame) TMap<FGameplayTag, int32> Buffer;
	/** Milestone isolation flag; see FBuildingInstance::bCountsTowardMilestones. */
	UPROPERTY(SaveGame) bool bCountsTowardMilestones = true;
};

/**
 * Runtime building instance.
 * IMPORTANT: This is a plain C++ struct living in UBuildingSubsystem, never a UObject/Actor.
 * The simulation owns the truth; Actors only subscribe to it for visuals.
 */
struct FBuildingInstance
{
	int32 Id = INDEX_NONE;
	FGameplayTag Type;
	int32 RecipeId = INDEX_NONE;

	FVector2D Position = FVector2D::ZeroVector;
	float Rotation = 0.f;
	float Radius = 64.f;

	// Crafting state
	float Progress = 0.f;
	bool  bCrafting = false;

	// Combined input/output buffer keyed by item tag.
	TMap<FGameplayTag, int32> Buffer;

	/**
	 * Whether items sunk by this building count toward milestone delivery
	 * totals. Test rigs set false on their sinks so test runs never advance
	 * milestones (progress stays clean for the player).
	 */
	bool bCountsTowardMilestones = true;

	//--------------------------------------------------------------------------
	// Splitter / Merger state (ignored unless the building def is a splitter).
	// RoundRobin's NextOutputIndex is the only mutable routing state; priority
	// and filter use link order / a static whitelist (set on placement).
	//--------------------------------------------------------------------------
	ESplitterMode     SplitterMode = ESplitterMode::Splitter;
	ESplitterStrategy SplitterStrategy = ESplitterStrategy::RoundRobin;
	/** Index of the next output link to try (RoundRobin only). */
	int32             NextOutputIndex = 0;
	/** Per-output-link allowed item tags (Filter only). Indexed by link order. */
	TArray<TArray<FGameplayTag>> FilterWhitelist;

	bool IsValid() const { return Id != INDEX_NONE; }
};


//==========================================================================
// Continuous-position belt model (Factorio-style)
//==========================================================================
// Design rationale:
//   - A belt is a 1D track of fixed Length, with Start (where items enter)
//     and End (where items leave). Items have a continuous Distance in
//     [0, Length] along the belt.
//   - Items in FBeltState.Items are kept sorted by Distance DESCENDING:
//       Items[0]          is at the head (closest to End)
//       Items.Last()      is at the tail (closest to Start)
//     This makes the per-tick update a single forward pass that only needs
//     to look at "the item ahead" to prevent overlap.
//   - Backpressure is emergent: when End cannot discharge (downstream full),
//     the head item stops; the next item stops one gap behind it; and so on.
//     No special-case code — just the gap check.
//==========================================================================

/** A single item riding on a belt. Pure data; no UObject. */
struct FBeltItem
{
	/** Item type tag (e.g. Item.Ore.Iron). */
	FGameplayTag Item;
	/** Distance from Start, in world units. Range [0, BeltLength]. */
	float Distance = 0.f;
};

/** Savable form of FBeltItem. */
USTRUCT(BlueprintType)
struct FBeltItemSave
{
	GENERATED_BODY()
	UPROPERTY(SaveGame) FGameplayTag Item;
	UPROPERTY(SaveGame) float Distance = 0.f;
};

/**
 * Per-belt runtime state. Stored inside ULogisticsSubsystem keyed by belt id.
 * Items are kept sorted by Distance descending (head first).
 */
struct FBeltState
{
	/** Total belt length in world units (arc length of Path). */
	float Length = 256.f;
	/** Per-second speed of items on this belt. Initialized from
	 *  ULogisticsSubsystem::BeltSpeedUU (the authoritative constant); the
	 *  default here only covers pre-initialization states. */
	float Speed = 200.f;
	/** Min gap kept between items (their bounding size). Keep in sync with ULogisticsSubsystem::BeltItemSize. */
	float ItemSize = 24.f;
	/**
	 * World-space polyline from the source's output port to the target's
	 * input port (port -> waypoints -> port). Saved in FBeltSaveData and
	 * restored on load; only old saves rebuild it from building geometry.
	 */
	TArray<FVector2D> Path;
	/** Items, head-first (descending Distance). */
	TArray<FBeltItem> Items;

	/** Distance of the head item, or Length if empty. */
	float HeadDistance() const { return Items.Num() > 0 ? Items[0].Distance : 0.f; }
};

/** Savable snapshot of a belt. */
USTRUCT(BlueprintType)
struct FBeltSaveData
{
	GENERATED_BODY()
	UPROPERTY(SaveGame) int32 BeltId = INDEX_NONE;
	UPROPERTY(SaveGame) float Length = 256.f;
	UPROPERTY(SaveGame) float Speed = 200.f;
	/** Keep in sync with ULogisticsSubsystem::BeltItemSize. */
	UPROPERTY(SaveGame) float ItemSize = 24.f;
	/** World-space polyline (port -> waypoints -> port). Old saves have none — rebuilt as a straight line on load. */
	UPROPERTY(SaveGame) TArray<FVector2D> Path;
	UPROPERTY(SaveGame) TArray<FBeltItemSave> Items;
};
