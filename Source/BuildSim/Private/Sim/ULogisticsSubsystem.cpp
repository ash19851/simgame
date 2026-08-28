#include "Sim/ULogisticsSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/UEconomySubsystem.h"
#include "Sim/Data/UBuildingDataAsset.h"

DEFINE_LOG_CATEGORY_STATIC(LogLogistics, Log, All);

void ULogisticsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Buildings = Collection.InitializeDependency<UBuildingSubsystem>();
	check(Buildings);
}

void ULogisticsSubsystem::Deinitialize()
{
}

uint64 ULogisticsSubsystem::MakeKey(int32 From, int32 To)
{
	// Pack two int32s into one uint64 key. Belts are directed, so (A,B) and
	// (B,A) are distinct edges.
	return (static_cast<uint64>(From) << 32) | static_cast<uint64>(static_cast<uint32>(To));
}

/** Total arc length of a world-space polyline. */
static float ComputePathLength(const TArray<FVector2D>& Path)
{
	float Total = 0.f;
	for (int32 i = 1; i < Path.Num(); ++i)
	{
		Total += FVector2D::Distance(Path[i - 1], Path[i]);
	}
	return Total;
}

/**
 * Appends a path point unless it duplicates the last one (within 1uu).
 * Keeps the polyline free of degenerate zero-length segments.
 */
static void AppendPathPoint(TArray<FVector2D>& Path, const FVector2D& Point)
{
	if (Path.Num() > 0 && Path.Last().Equals(Point, 1.f)) return;
	Path.Add(Point);
}

TArray<FVector2D> ULogisticsSubsystem::BuildBeltPath(int32 From, int32 To, const TArray<FVector2D>& Waypoints) const
{
	// Path = source output port, drag waypoints, target input port. The
	// endpoints always come from building geometry; waypoints only route
	// in between. Duplicate points are dropped by AppendPathPoint.
	TArray<FVector2D> Path;
	Path.Reserve(2 + Waypoints.Num());
	AppendPathPoint(Path, Buildings ? Buildings->GetOutputPortWorld(From) : FVector2D::ZeroVector);
	for (const FVector2D& W : Waypoints)
	{
		AppendPathPoint(Path, W);
	}
	AppendPathPoint(Path, Buildings ? Buildings->GetInputPortWorld(To) : FVector2D::ZeroVector);
	// Zero-length belts are legal: two adjacent buildings can have coincident
	// ports (items hand off instantly). Keep the "path always has >= 2 points"
	// invariant for renderers and sim.validate by duplicating the lone point
	// (copy first — Add(Path[0]) would alias the container being modified).
	if (Path.Num() == 1)
	{
		const FVector2D Only = Path[0];
		Path.Add(Only);
	}
	return Path;
}

bool ULogisticsSubsystem::Connect(int32 From, int32 To, const TArray<FVector2D>& Waypoints)
{
	if (!Buildings->Find(From) || !Buildings->Find(To)) return false;
	if (From == To) return false;

	const uint64 Key = MakeKey(From, To);
	if (BeltStates.Contains(Key)) return false;  // no duplicate edges

	// Add to edge list.
	FLink& L = Links.AddDefaulted_GetRef();
	L.From = From;
	L.To   = To;

	// Initialize belt state. Geometry comes from the port/waypoint Path; speed
	// is a global constant for now; in real content it would come from the
	// belt building's UBuildingDataAsset.
	FBeltState State;
	State.Path     = BuildBeltPath(From, To, Waypoints);
	State.Length   = ComputePathLength(State.Path);
	State.Speed    = BeltSpeedUU;
	State.ItemSize = BeltItemSize;
	BeltStates.Add(Key, MoveTemp(State));

	RebuildOutboundCache();
	++LinksVersion;
	return true;
}

bool ULogisticsSubsystem::Disconnect(int32 From, int32 To)
{
	const uint64 Key = MakeKey(From, To);
	if (!BeltStates.Remove(Key)) return false;

	for (int32 i = 0; i < Links.Num(); ++i)
	{
		if (Links[i].From == From && Links[i].To == To)
		{
			Links.RemoveAtSwap(i);
			break;
		}
	}
	RebuildOutboundCache();
	++LinksVersion;
	return true;
}

void ULogisticsSubsystem::OnBuildingRemoved(int32 RemovedId)
{
	// Drop every edge touching this building.
	for (int32 i = Links.Num() - 1; i >= 0; --i)
	{
		if (Links[i].From == RemovedId || Links[i].To == RemovedId)
		{
			BeltStates.Remove(MakeKey(Links[i].From, Links[i].To));
			Links.RemoveAtSwap(i);
		}
	}
	RebuildOutboundCache();
	++LinksVersion;
}

void ULogisticsSubsystem::RebuildOutboundCache()
{
	OutboundCache.Reset();
	for (const FLink& L : Links)
	{
		OutboundCache.FindOrAdd(L.From).Add(L.To);
	}
}

const TArray<int32>* ULogisticsSubsystem::GetOutbound(int32 From) const
{
	return OutboundCache.Find(From);
}

FBeltState* ULogisticsSubsystem::FindBeltMut(int32 From, int32 To)
{
	return BeltStates.Find(MakeKey(From, To));
}

const FBeltState* ULogisticsSubsystem::FindBelt(int32 From, int32 To) const
{
	return BeltStates.Find(MakeKey(From, To));
}

FVector2D ULogisticsSubsystem::EvalBeltPosition(const FBeltState& Belt, float Distance) const
{
	if (Belt.Path.Num() == 0) return FVector2D::ZeroVector;
	if (Belt.Path.Num() == 1) return Belt.Path[0];

	// Generic polyline walk: consume Distance segment by segment (arc length),
	// works for any number of points (two-point paths included).
	float Remaining = FMath::Clamp(Distance, 0.f, Belt.Length);
	for (int32 i = 1; i < Belt.Path.Num(); ++i)
	{
		const FVector2D Seg = Belt.Path[i] - Belt.Path[i - 1];
		const float SegLen = Seg.Size();
		if (SegLen <= KINDA_SMALL_NUMBER) continue;  // skip degenerate segments
		if (Remaining <= SegLen)
		{
			return Belt.Path[i - 1] + Seg * (Remaining / SegLen);
		}
		Remaining -= SegLen;
	}
	return Belt.Path.Last();
}

/** Low-level: try to insert one item at the tail of a specific belt. */
static bool TryInsertAtTail(FBeltState* Belt, FGameplayTag Item)
{
	if (!Belt) return false;
	float InsertAt = 0.f;
	if (Belt->Items.Num() > 0)
	{
		const float Tail = Belt->Items.Last().Distance;
		InsertAt = Tail - Belt->ItemSize;
		if (InsertAt < 0.f) return false;  // no room
	}
	FBeltItem& NewItem = Belt->Items.AddDefaulted_GetRef();
	NewItem.Item = Item;
	NewItem.Distance = InsertAt;
	return true;
}

bool ULogisticsSubsystem::PushOneWithRouting(int32 From, FGameplayTag Item)
{
	const TArray<int32>* Out = GetOutbound(From);
	if (!Out || Out->Num() == 0) return false;

	FBuildingInstance* SourceBuilding = Buildings ? Buildings->FindMut(From) : nullptr;
	const UBuildingDataAsset* SourceDef = SourceBuilding ? Buildings->FindDefinition(SourceBuilding->Type) : nullptr;
	const bool bIsSplitter = SourceDef && SourceDef->bIsSplitter;

	// Plain buildings (miner/factory) and Mergers (single output): just push
	// to the (only) outbound belt in order.
	if (!bIsSplitter || Out->Num() == 1)
	{
		for (int32 To : *Out)
		{
			if (TryInsertAtTail(FindBeltMut(From, To), Item)) return true;
		}
		return false;
	}

	//--------------------------------------------------------------------------
	// Splitter with multiple outputs: route by strategy.
	//--------------------------------------------------------------------------
	const int32 N = Out->Num();
	switch (SourceBuilding->SplitterStrategy)
	{
		case ESplitterStrategy::RoundRobin:
		{
			// Try each output in turn starting from NextOutputIndex; whichever
			// accepts the item advances the cursor.
			for (int32 Step = 0; Step < N; ++Step)
			{
				const int32 Idx = (SourceBuilding->NextOutputIndex + Step) % N;
				const int32 To = (*Out)[Idx];
				if (TryInsertAtTail(FindBeltMut(From, To), Item))
				{
					SourceBuilding->NextOutputIndex = (Idx + 1) % N;
					return true;
				}
			}
			return false;
		}
		case ESplitterStrategy::Priority:
		{
			// Lower link index = higher priority. First link with room wins.
			for (int32 Idx = 0; Idx < N; ++Idx)
			{
				const int32 To = (*Out)[Idx];
				if (TryInsertAtTail(FindBeltMut(From, To), Item)) return true;
			}
			return false;
		}
		case ESplitterStrategy::Filter:
		{
			// Per-link whitelist. The whitelist arrays are indexed by link order;
			// if no whitelist is configured (empty), Filter falls back to "all".
			for (int32 Idx = 0; Idx < N; ++Idx)
			{
				const int32 To = (*Out)[Idx];
				const bool bAllowed =
					Idx >= SourceBuilding->FilterWhitelist.Num() ||
					SourceBuilding->FilterWhitelist[Idx].Num() == 0 ||
					SourceBuilding->FilterWhitelist[Idx].Contains(Item);
				if (bAllowed && TryInsertAtTail(FindBeltMut(From, To), Item)) return true;
			}
			return false;
		}
	}
	return false;
}

int32 ULogisticsSubsystem::PushItems(int32 From, FGameplayTag Item, int32 Count)
{
	int32 Pushed = 0;
	while (Pushed < Count)
	{
		if (!PushOneWithRouting(From, Item)) break;
		++Pushed;
	}
	return Pushed;
}

bool ULogisticsSubsystem::RestoreBeltItems(int32 From, int32 To, const TArray<FBeltItem>& Items)
{
	FBeltState* Belt = FindBeltMut(From, To);
	if (!Belt) return false;
	// Snapshot items are already head-first (descending Distance); the next
	// Tick's head-first pass re-validates ordering and gaps naturally.
	Belt->Items = Items;
	return true;
}

void ULogisticsSubsystem::Tick(float Dt)
{
	for (const FLink& L : Links)
	{
		FBeltState* Belt = FindBeltMut(L.From, L.To);
		if (!Belt) continue;

		FBuildingInstance* Dst = Buildings->FindMut(L.To);
		const UBuildingDataAsset* DstDef = Dst ? Buildings->FindDefinition(Dst->Type) : nullptr;
		const bool  bDstIsBelt     = DstDef ? DstDef->bIsBelt : false;
		const bool  bDstIsSplitter = DstDef ? DstDef->bIsSplitter : false;
		const int32 DstCap         = DstDef ? DstDef->BufferCapacityPerItem : 50;

		const float BeltSpeed = Belt->Speed * Dt;

		//----------------------------------------------------------------------
		// 1. Advance items head-first. Items[] is descending by Distance,
		//    so Items[0] is the head. The cap for each item is either the belt
		//    End, or (itemAhead.Distance - ItemSize) for following items.
		//----------------------------------------------------------------------
		float Ahead = Belt->Length;  // virtual "item ahead" of the head = End
		for (int32 i = 0; i < Belt->Items.Num(); ++i)
		{
			FBeltItem& It = Belt->Items[i];
			const float MaxReach = Ahead;
			const float Desired = It.Distance + BeltSpeed;
			It.Distance = FMath::Min(Desired, MaxReach);
			// Next item's cap is (this.Distance - ItemSize).
			Ahead = It.Distance - Belt->ItemSize;
		}

		//----------------------------------------------------------------------
		// 2. Discharge head item(s) at End.
		//    - Downstream is a belt: pass-through to the downstream belt's tail
		//      (PushItems handles capacity). Belt building's buffer is never
		//      touched — belts are pure logistics conduits.
		//    - Downstream is a producer/consumer: push into its building buffer.
		//    If neither path accepts, the item stays at End (backpressure).
		//----------------------------------------------------------------------
		bool bKeepDischarging = true;
		while (bKeepDischarging && Belt->Items.Num() > 0)
		{
			FBeltItem& Head = Belt->Items[0];
			if (Head.Distance < Belt->Length - KINDA_SMALL_NUMBER)
			{
				bKeepDischarging = false;
				break;
			}

			if (bDstIsBelt || bDstIsSplitter)
			{
				// Pass-through for belts AND splitters: hand the item to the
				// downstream node's outbound belt(s). For splitters,
				// PushItems consults the routing strategy. Neither belts nor
				// splitters hold items in their building buffer.
				const int32 Pushed = PushItems(L.To, Head.Item, 1);
				if (Pushed > 0)
				{
					Belt->Items.RemoveAt(0, 1, EAllowShrinking::No);
				}
				else
				{
					bKeepDischarging = false;  // downstream can't accept
				}
			}
			else if (Dst)
			{
				const int32* Have = Dst->Buffer.Find(Head.Item);
				const int32 Cur = Have ? *Have : 0;
				if (Cur < DstCap)
				{
					int32& Slot = Dst->Buffer.FindOrAdd(Head.Item);
					++Slot;
					Belt->Items.RemoveAt(0, 1, EAllowShrinking::No);
				}
				else
				{
					bKeepDischarging = false;  // downstream buffer full
				}
			}
			else
			{
				bKeepDischarging = false;
			}
		}
	}
}

int32 ULogisticsSubsystem::CountAllItems() const
{
	int32 Total = 0;
	for (const auto& KVP : BeltStates)
	{
		Total += KVP.Value.Items.Num();
	}
	return Total;
}

void ULogisticsSubsystem::GatherBeltSaveData(TArray<FBeltSaveData>& Out) const
{
	Out.Reset(BeltStates.Num());
	for (const FLink& L : Links)
	{
		const FBeltState* B = FindBelt(L.From, L.To);
		if (!B) continue;
		FBeltSaveData& S = Out.AddDefaulted_GetRef();
		S.BeltId = static_cast<int32>(Out.Num() - 1);
		S.Length = B->Length;
		S.Speed  = B->Speed;
		S.ItemSize = B->ItemSize;
		S.Path = B->Path;
		for (const FBeltItem& It : B->Items)
		{
			FBeltItemSave& IS = S.Items.AddDefaulted_GetRef();
			IS.Item = It.Item;
			IS.Distance = It.Distance;
		}
	}
}

void ULogisticsSubsystem::LoadBeltSaveData(const TArray<FBeltSaveData>& In)
{
	BeltStates.Reset();
	for (int32 i = 0; i < Links.Num() && i < In.Num(); ++i)
	{
		const FBeltSaveData& Src = In[i];
		FBeltState Dst;
		Dst.Length = Src.Length;
		Dst.Speed  = Src.Speed;
		Dst.ItemSize = Src.ItemSize;
		// Prefer the saved Path (dragged corners survive load). Old saves have
		// no Path — fall back to a straight port-to-port rebuild.
		Dst.Path = Src.Path.Num() >= 2
			? Src.Path
			: BuildBeltPath(Links[i].From, Links[i].To, {});
		Dst.Items.Reset(Src.Items.Num());
		for (const FBeltItemSave& IS : Src.Items)
		{
			FBeltItem It;
			It.Item = IS.Item;
			It.Distance = IS.Distance;
			Dst.Items.Add(It);
		}
		BeltStates.Add(MakeKey(Links[i].From, Links[i].To), MoveTemp(Dst));
	}
}

void ULogisticsSubsystem::RestoreLinks(const TArray<FLink>& InLinks)
{
	Links.Reset();
	BeltStates.Reset();
	for (const FLink& L : InLinks)
	{
		Links.Add(L);
		FBeltState State;
		// Links carry no path info, so build straight lines here; belts with
		// saved paths are overwritten right after by LoadBeltSaveData.
		State.Path     = BuildBeltPath(L.From, L.To, {});
		State.Length   = ComputePathLength(State.Path);
		State.Speed    = BeltSpeedUU;
		State.ItemSize = BeltItemSize;
		BeltStates.Add(MakeKey(L.From, L.To), MoveTemp(State));
	}
	RebuildOutboundCache();
	++LinksVersion;
}
