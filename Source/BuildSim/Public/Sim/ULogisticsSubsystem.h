#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Sim/SimTypes.h"
#include "ULogisticsSubsystem.generated.h"

class UBuildingSubsystem;
class UBuildingDataAsset;

/**
 * Continuous-position belt logistics.
 *
 * A belt is a directed edge from one building's output to another's input, but
 * unlike the old "saturated" abstraction, items now have a real position on
 * the belt and travel continuously. This produces:
 *   - visible flow (once a renderer is added)
 *   - emergent backpressure (downstream full -> belt stacks up)
 *   - the substrate for splitters/mergers/priority (Phase C)
 *
 * Per-tick algorithm (per belt):
 *   1. Advance every item by Speed*Dt, capped by the item ahead (gap = ItemSize).
 *   2. If the head item reaches the End, try to discharge it into the To
 *      building's buffer. If the buffer is full, leave it at End (head-of-line
 *      block) — items behind it will then stop one gap away on the next tick.
 *
 * Insertion: when the EconomySubsystem produces items in a building that has
 * outgoing belts, it calls PushItems() to load them onto the belt's tail.
 */
UCLASS()
class ULogisticsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	/**
	 * Creates a belt edge from A to B. A belt's geometry (length/speed) is
	 * derived from the distance between buildings and the belt def's speed.
	 */
	UFUNCTION(BlueprintCallable, Category = Sim)
	bool Connect(int32 From, int32 To);

	/** Removes a belt edge and drops its items. */
	UFUNCTION(BlueprintCallable, Category = Sim)
	bool Disconnect(int32 From, int32 To);

	/** Advances all belts by Dt sim-seconds. */
	void Tick(float Dt);

	/**
	 * Pushes up to Count items of the given type onto the belt leaving From.
	 * Returns the number actually accepted (belt may be full at the tail).
	 * Used by EconomySubsystem to discharge miner/factory output.
	 *
	 * For buildings with multiple outgoing belts (splitters), the routing
	 * policy decides which belt accepts; RoundRobin rotates, Priority tries
	 * links in order, Filter consults the per-link whitelist.
	 */
	int32 PushItems(int32 From, FGameplayTag Item, int32 Count);

	/** Read-only access to belt state for inspection/debug rendering. */
	const FBeltState* FindBelt(int32 From, int32 To) const;

	const TArray<FLink>& GetLinks() const { return Links; }

	/**
	 * Iterates every item on every belt, calling the visitor with:
	 *   (LinkFromPos, LinkToPos, Item, Distance)
	 * Used by the renderer to convert sim-space items into world transforms.
	 */
	template <typename VisitorT>
	void ForEachItemWorld(VisitorT&& Visitor) const;

	/** Total item count across all belts (for stats/debug). */
	int32 CountAllItems() const;

	/** Called by BuildingSubsystem when a building is removed. */
	void OnBuildingRemoved(int32 RemovedId);

	//~ Save/load
	void GatherBeltSaveData(TArray<FBeltSaveData>& Out) const;
	void LoadBeltSaveData(const TArray<FBeltSaveData>& In);

	/** Rebuilds belt states for the given links (used during load before
	 *  per-belt item data is re-applied via LoadBeltSaveData). */
	void RestoreLinks(const TArray<FLink>& InLinks);

protected:
	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;

private:
	/** Edge list (kept for compatibility / save / debug). */
	UPROPERTY() TArray<FLink> Links;

	/** Per-edge belt state, keyed by From-To pair. */
	TMap<uint64, FBeltState> BeltStates;

	/** From-id -> list of outbound targets, in link order. Rebuilt on link changes. */
	TMap<int32, TArray<int32>> OutboundCache;
	// Helpers
	static uint64 MakeKey(int32 From, int32 To);
	FBeltState* FindBeltMut(int32 From, int32 To);
	float ComputeBeltLength(int32 From, int32 To) const;

	/** Rebuilds the from-id -> outbound-link-list cache. Called whenever links change. */
	void RebuildOutboundCache();

	/**
	 * Tries to push one item onto one of the source's outbound belts, honoring
	 * the source's splitter strategy. Returns true if pushed.
	 */
	bool PushOneWithRouting(int32 From, FGameplayTag Item);

	/** Lists outbound link targets for a building, in link order. */
	const TArray<int32>* GetOutbound(int32 From) const;
};

// Template implementation must be in the header. We keep the building lookup
// via a forwarded accessor to avoid pulling BuildingSubsystem.h here.
template <typename VisitorT>
inline void ULogisticsSubsystem::ForEachItemWorld(VisitorT&& Visitor) const
{
	// Lazy lookup of positions through the Buildings subsystem. We resolve it
	// once at the start via the GameInstance to avoid including the header.
	for (const FLink& L : Links)
	{
		const FBeltState* B = FindBelt(L.From, L.To);
		if (!B) continue;

		// Positions are resolved by the caller (renderer) since it has the
		// BuildingSubsystem handy; we pass through From/To ids + distance.
		for (const FBeltItem& It : B->Items)
		{
			Visitor(L.From, L.To, B->Length, It.Item, It.Distance);
		}
	}
}
