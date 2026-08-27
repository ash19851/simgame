#include "Sim/UEconomySubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Engine/StreamableManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogEconomy, Log, All);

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
	for (FBuildingInstance& B : Buildings->GetAllMut())
	{
		const UBuildingDataAsset* Def = Buildings->FindDefinition(B.Type);
		if (!Def) continue;

		// Belts/splitters are logistics nodes, not crafters — their items live
		// in ULogisticsSubsystem (belts in FBeltState, splitters forward
		// straight through). Skipping them here keeps Economy on production.
		if (Def->bIsBelt || Def->bIsSplitter) continue;

		// Dispatch by capability rather than by enum, so a single building can
		// both mine and craft if a designer configures it that way.
		if (Def->MinedItem.IsValid() && Def->MinedPerCycle > 0)
		{
			TickMiner(B, Dt, Def);
		}

		if (Def->Recipes.Num() > 0 && B.RecipeId != INDEX_NONE && B.RecipeId < Def->Recipes.Num())
		{
			TickFactory(B, Dt, Def);
		}

		// Push any buffered output onto outgoing belts. With continuous belts,
		// a building's buffer is a transient holding area: produced items
		// belong on the belt, not in the building.
		DischargeToBelts(B, Def);
	}
}

void UEconomySubsystem::TickMiner(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def)
{
	// accumulate progress; each time we cross MineInterval, dump a batch.
	// Reuse Progress field while not crafting; that's safe because miner has no recipe.
	B.Progress += Dt;

	const float Interval = FMath::Max(0.01f, Def->MineInterval);
	while (B.Progress >= Interval)
	{
		B.Progress -= Interval;
		AddItems(B.Buffer, Def->MinedItem, Def->MinedPerCycle, Def->BufferCapacityPerItem);
	}
}

void UEconomySubsystem::TickFactory(FBuildingInstance& B, float Dt, const UBuildingDataAsset* Def)
{
	const URecipeDataAsset* Recipe = Def->Recipes[B.RecipeId].Get();
	if (!Recipe) return;

	if (!B.bCrafting)
	{
		// try to start a craft
		if (Recipe->CanStart(B.Buffer))
		{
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
}
