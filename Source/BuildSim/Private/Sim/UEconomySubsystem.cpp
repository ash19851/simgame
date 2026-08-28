#include "Sim/UEconomySubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Engine/StreamableManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogEconomy, Log, All);

/** Sum of every stack in the building's buffer. */
static int32 BufferTotal(const FBuildingInstance& B)
{
	int32 Total = 0;
	for (const TPair<FGameplayTag, int32>& KVP : B.Buffer)
	{
		Total += KVP.Value;
	}
	return Total;
}

void UEconomySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Buildings  = Collection.InitializeDependency<UBuildingSubsystem>();
	Logistics  = Collection.InitializeDependency<ULogisticsSubsystem>();
	check(Buildings && Logistics);
}

void UEconomySubsystem::Deinitialize()
{
}

/** Attempts to flush a building's buffer onto its outgoing belts. */
void UEconomySubsystem::DischargeToBelts(FBuildingInstance& B, const UBuildingDataAsset* Def)
{
	if (!Logistics) return;

	// Factories with an assigned recipe keep their INPUTS for their own next
	// cycle — pushing them downstream would starve the crafter (and made the
	// multi-material gear line impossible). Miners/no-recipe buildings have
	// no reserved items and discharge everything.
	const URecipeDataAsset* Recipe = nullptr;
	if (Def && Def->Recipes.Num() > 0 && B.RecipeId != INDEX_NONE && B.RecipeId < Def->Recipes.Num())
	{
		Recipe = Def->Recipes[B.RecipeId].Get();
	}

	// Snapshot keys so we can mutate the buffer while iterating.
	TArray<FGameplayTag> Keys;
	B.Buffer.GenerateKeyArray(Keys);
	for (const FGameplayTag& Item : Keys)
	{
		if (Recipe && Recipe->Inputs.ContainsByPredicate(
			[&Item](const FItemStack& In) { return In.Item == Item; }))
		{
			continue;  // reserved as recipe input
		}

		int32 Count = B.Buffer[Item];
		if (Count <= 0) continue;
		const int32 Pushed = Logistics->PushItems(B.Id, Item, Count);
		if (Pushed > 0)
		{
			int32& Slot = B.Buffer[Item];
			Slot -= Pushed;
			if (Slot <= 0) B.Buffer.Remove(Item);
		}
	}
}

int32 UEconomySubsystem::GetItemCount(const TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item)
{
	const int32* P = Buffer.Find(Item);
	return P ? *P : 0;
}

bool UEconomySubsystem::HasItems(const TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count)
{
	return GetItemCount(Buffer, Item) >= Count;
}

void UEconomySubsystem::AddItems(TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count, int32 CapacityPerItem)
{
	if (Count <= 0 || !Item.IsValid()) return;
	int32& Cur = Buffer.FindOrAdd(Item);
	const int32 Room = FMath::Max(0, CapacityPerItem - Cur);
	Cur += FMath::Min(Count, Room);
}

bool UEconomySubsystem::TryTake(TMap<FGameplayTag, int32>& Buffer, FGameplayTag Item, int32 Count)
{
	if (Count <= 0) return true;
	int32* P = Buffer.Find(Item);
	if (!P || *P < Count) return false;
	*P -= Count;
	if (*P <= 0) Buffer.Remove(Item);
	return true;
}

void UEconomySubsystem::Tick(float Dt)
{
	// Compaction: demolished ids linger in RateTable, and a rig's ClearAll
	// resets NextId (ids get reused). Once stale entries could outweigh live
	// ones, drop everything that no longer names a building.
	if (RateTable.Num() > Buildings->Count() * 2 + 64)
	{
		TSet<int32> Live;
		for (const FBuildingInstance& B : Buildings->GetAll())
		{
			Live.Add(B.Id);
		}
		for (TMap<int32, FBuildingRateState>::TIterator It = RateTable.CreateIterator(); It; ++It)
		{
			if (!Live.Contains(It->Key)) It.RemoveCurrent();
		}
	}

	for (FBuildingInstance& B : Buildings->GetAllMut())
	{
		const UBuildingDataAsset* Def = Buildings->FindDefinition(B.Type);
		if (!Def) continue;

		// Belts/splitters are logistics nodes, not crafters — their items live
		// in ULogisticsSubsystem (belts in FBeltState, splitters forward
		// straight through). Skipping them here keeps Economy on production.
		// Rates v1 excludes belts too, so they carry no rate record at all.
		if (Def->bIsBelt || Def->bIsSplitter) continue;

		if (B.Type == FSimGameplayTags::Building_Sink())
		{
			// Sink inflow = buffer growth since the previous tick: items
			// arrive via Logistics, which runs right after Economy in the
			// step, so this observes last tick's arrivals. Sinks only ever
			// receive (they never discharge — capacity is effectively huge).
			FBuildingRateState& S = RateTable.FindOrAdd(B.Id);
			const int32 Total = BufferTotal(B);
			FeedRates(B.Id, 0.f, static_cast<float>(FMath::Max(0, Total - S.LastSinkTotal)), Dt);
			S.LastSinkTotal = Total;
			S.State = ComputeWorkState(B, Def, S);
			continue;
		}

		int32 Produced = 0;
		int32 Consumed = 0;

		// Dispatch by capability rather than by enum, so a single building can
		// both mine and craft if a designer configures it that way.
		if (Def->MinedItem.IsValid() && Def->MinedPerCycle > 0)
		{
			Produced += TickMiner(B, Dt, Def);
		}

		if (Def->Recipes.Num() > 0 && B.RecipeId != INDEX_NONE && B.RecipeId < Def->Recipes.Num())
		{
			TickFactory(B, Dt, Def, Consumed, Produced);
		}

		// Push any buffered output onto outgoing belts. With continuous belts,
		// a building's buffer is a transient holding area: produced items
		// belong on the belt, not in the building.
		DischargeToBelts(B, Def);

		// Rate bookkeeping: zero-count feeds decay the EMA toward zero, so
		// idle stretches read as (near) zero rate instead of going stale.
		FeedRates(B.Id, static_cast<float>(Produced), static_cast<float>(Consumed), Dt);
		FBuildingRateState& S = RateTable.FindChecked(B.Id);
		S.State = ComputeWorkState(B, Def, S);
	}
}

int32 UEconomySubsystem::TickMiner(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def)
{
	// accumulate progress; each time we cross MineInterval, dump a batch.
	// Reuse Progress field while not crafting; that's safe because miner has no recipe.
	const int32 Before = BufferTotal(B);
	B.Progress += Dt;

	const float Interval = FMath::Max(0.01f, Def->MineInterval);
	while (B.Progress >= Interval)
	{
		B.Progress -= Interval;
		AddItems(B.Buffer, Def->MinedItem, Def->MinedPerCycle, Def->BufferCapacityPerItem);
	}
	// Accepted items only: AddItems clamps at the buffer cap, so a choked
	// miner (no belts, everything full) honestly reports zero production.
	return BufferTotal(B) - Before;
}

void UEconomySubsystem::TickFactory(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def, int32& OutConsumed, int32& OutProduced)
{
	const URecipeDataAsset* Recipe = Def->Recipes[B.RecipeId].Get();
	if (!Recipe) return;

	const int32 Before = BufferTotal(B);

	if (!B.bCrafting)
	{
		// try to start a craft
		if (Recipe->CanStart(B.Buffer))
		{
			// CanStart guarantees every input stack is present, so the
			// declared counts are exactly what ConsumeInputs removes.
			for (const FItemStack& In : Recipe->Inputs)
			{
				OutConsumed += In.Count;
			}
			Recipe->ConsumeInputs(B.Buffer);
			B.bCrafting = true;
			B.Progress = 0.f;
		}
	}

	if (B.bCrafting)
	{
		B.Progress += Dt / FMath::Max(0.01f, Recipe->Duration);
		if (B.Progress >= 1.f)
		{
			for (const FRecipeOutput& Out : Recipe->Outputs)
			{
				AddItems(B.Buffer, Out.Item, Out.Count, Def->BufferCapacityPerItem);
			}
			B.bCrafting = false;
			B.Progress = 0.f;
		}
	}

	// Buffer delta is net (outputs accepted minus inputs eaten); adding the
	// consumption back yields the accepted production even when the output
	// buffer clamp swallowed part of a batch.
	OutProduced += (BufferTotal(B) - Before) + OutConsumed;
}

//~ Phase 18: rate estimation + bottleneck feedback ---------------------------

void UEconomySubsystem::FeedRates(int32 Id, float OutCount, float InCount, float Dt)
{
	FBuildingRateState& S = RateTable.FindOrAdd(Id);
	// instant = items this tick / Dt (items per second), EMA-smoothed with
	// alpha = 1 - exp(-Dt / Tau). Dt is always the fixed 0.1s SimDt here
	// (USimRootSubsystem::StepSimulation), but the exp form is dt-agnostic.
	const float Alpha = 1.f - FMath::Exp(-Dt / RateTauSeconds);
	S.OutPerSec = FMath::Lerp(S.OutPerSec, OutCount / Dt, Alpha);
	S.InPerSec  = FMath::Lerp(S.InPerSec, InCount / Dt, Alpha);
	if (OutCount > 0.f || InCount > 0.f)
	{
		S.bHasSample = true;
	}
}

EBuildingWorkState UEconomySubsystem::ComputeWorkState(const FBuildingInstance& B, const UBuildingDataAsset* Def, const FBuildingRateState& S) const
{
	const bool bHasRecipe = Def && Def->Recipes.Num() > 0
		&& B.RecipeId != INDEX_NONE && B.RecipeId < Def->Recipes.Num();

	if (bHasRecipe)
	{
		const URecipeDataAsset* Recipe = Def->Recipes[B.RecipeId].Get();

		// 缺料: not crafting and the inputs can't fund the next cycle. Inputs
		// are eaten upfront, so a crafting building never starves mid-cycle —
		// starvation only shows at the transition between cycles.
		if (!B.bCrafting && (!Recipe || !Recipe->CanStart(B.Buffer)))
		{
			return EBuildingWorkState::Starved;
		}

		// 满料: a non-reserved item sitting at the buffer cap means discharge
		// is blocked. DischargeToBelts has no ready-made failure signal, so
		// this is the buffer-full judgment the spec allows.
		if (Recipe)
		{
			for (const TPair<FGameplayTag, int32>& KVP : B.Buffer)
			{
				if (KVP.Value < Def->BufferCapacityPerItem) continue;
				const bool bReserved = Recipe->Inputs.ContainsByPredicate(
					[&KVP](const FItemStack& In) { return In.Item == KVP.Key; });
				if (!bReserved) return EBuildingWorkState::Full;
			}
		}

		// 工作中: mid-cycle. (Post-dispatch, a can-start-not-crafting state
		// cannot persist — TickFactory would have started it this very tick.)
		if (B.bCrafting) return EBuildingWorkState::Working;
		return EBuildingWorkState::Idle;
	}

	// No recipe: miners read as working while they produce, sinks while they
	// receive; anything else is idle. (矿机持续产出不算待机。)
	if (Def && Def->MinedItem.IsValid() && S.OutPerSec > TinyRate)
	{
		return EBuildingWorkState::Working;
	}
	if (B.Type == FSimGameplayTags::Building_Sink() && S.InPerSec > TinyRate)
	{
		return EBuildingWorkState::Working;
	}
	return EBuildingWorkState::Idle;
}

bool UEconomySubsystem::GetBuildingRates(int32 Id, float& OutPerMin, float& InPerMin) const
{
	const FBuildingRateState* S = RateTable.Find(Id);
	if (!S || !S->bHasSample) return false;
	OutPerMin = S->OutPerSec * 60.f;
	InPerMin  = S->InPerSec * 60.f;
	return true;
}

EBuildingWorkState UEconomySubsystem::GetBuildingWorkState(int32 Id) const
{
	const FBuildingRateState* S = RateTable.Find(Id);
	return S ? S->State : EBuildingWorkState::Idle;
}

const TCHAR* UEconomySubsystem::WorkStateToText(EBuildingWorkState State)
{
	switch (State)
	{
		case EBuildingWorkState::Working: return TEXT("工作中");
		case EBuildingWorkState::Starved: return TEXT("缺料");
		case EBuildingWorkState::Full:    return TEXT("满料");
		default:                          return TEXT("待机");
	}
}
