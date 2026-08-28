#include "Sim/UCurrencySubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/SimGameplayTags.h"

#include "Engine/Engine.h"

DEFINE_LOG_CATEGORY_STATIC(LogCurrency, Log, All);

void UCurrencySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Buildings = Collection.InitializeDependency<UBuildingSubsystem>();
	check(Buildings);

	Balance = StartingMoney;
	ResetSinkSnapshot();
	UpdateHud();
}

bool UCurrencySubsystem::CanAfford(int32 Cost) const
{
	return Balance >= Cost;
}

bool UCurrencySubsystem::TrySpend(int32 Cost)
{
	if (!CanAfford(Cost)) return false;
	SetBalance(Balance - Cost);
	return true;
}

void UCurrencySubsystem::AddMoney(int32 Amount)
{
	SetBalance(Balance + Amount);
}

void UCurrencySubsystem::SetBalance(int32 NewBalance)
{
	if (Balance == NewBalance) return;
	Balance = NewBalance;
	UE_LOG(LogCurrency, Log, TEXT("balance -> %d"), Balance);
	UpdateHud();
}

void UCurrencySubsystem::TickFromSim(float Dt)
{
	// Snapshot every sink's buffer by tag. Sinks are never consumed
	// (milestone progress reads the live buffer), so money accrues alongside
	// the buffer: only positive deltas pay. Demolition and loading older
	// saves produce negative deltas, which are filtered — never refunded.
	TMap<FGameplayTag, int32> Totals;
	for (const FBuildingInstance& B : Buildings->GetAll())
	{
		if (B.Type != FSimGameplayTags::Building_Sink()) continue;
		for (const TPair<FGameplayTag, int32>& KVP : B.Buffer)
		{
			Totals.FindOrAdd(KVP.Key) += KVP.Value;
		}
	}

	int32 Earned = 0;
	for (const TPair<FGameplayTag, int32>& KVP : Totals)
	{
		const int32* Old = SinkSnapshot.Find(KVP.Key);
		const int32 Delta = KVP.Value - (Old ? *Old : 0);
		if (Delta > 0)
		{
			Earned += Delta * ItemValue(KVP.Key);
		}
	}
	SinkSnapshot = MoveTemp(Totals);

	if (Earned > 0)
	{
		AddMoney(Earned);
	}
}

void UCurrencySubsystem::ResetSinkSnapshot()
{
	SinkSnapshot.Reset();
}

int32 UCurrencySubsystem::ItemValue(FGameplayTag Item)
{
	// Code price table, v1. Values follow processing depth: raw ore is
	// cheap, a controller is worth a small fortune.
	if (Item == FSimGameplayTags::Item_Ore_Iron() ||
		Item == FSimGameplayTags::Item_Ore_Copper())            return 1;
	if (Item == FSimGameplayTags::Item_Ingot_Iron() ||
		Item == FSimGameplayTags::Item_Ingot_Copper())          return 3;
	if (Item == FSimGameplayTags::Item_Part_Plate())            return 4;
	if (Item == FSimGameplayTags::Item_Part_Screw() ||
		Item == FSimGameplayTags::Item_Part_Wire())             return 2;
	if (Item == FSimGameplayTags::Item_Part_Gear())             return 6;
	if (Item == FSimGameplayTags::Item_Part_Circuit())          return 10;
	if (Item == FSimGameplayTags::Item_Part_Controller())       return 20;
	return 1;  // unknown tags: pocket change
}

int32 UCurrencySubsystem::BuildingCost(FGameplayTag Type)
{
	if (Type == FSimGameplayTags::Building_Miner())        return 40;
	if (Type == FSimGameplayTags::Building_MinerCopper())  return 40;
	if (Type == FSimGameplayTags::Building_Factory())      return 80;
	if (Type == FSimGameplayTags::Building_Splitter())     return 30;
	if (Type == FSimGameplayTags::Building_Sink())         return 0;
	if (Type == FSimGameplayTags::Building_Belt())         return BeltCellCost;
	return 0;  // unknown types place free (defensive; table covers all defs)
}

int32 UCurrencySubsystem::BeltConnectCost(FVector2D FromPort, FVector2D ToPort, const TArray<FVector2D>& Waypoints)
{
	float Length = 0.f;
	FVector2D Prev = FromPort;
	for (const FVector2D& P : Waypoints)
	{
		Length += FVector2D::Distance(Prev, P);
		Prev = P;
	}
	Length += FVector2D::Distance(Prev, ToPort);

	const float Cells = Length / USimRootSubsystem::GridCellSize;
	return FMath::Max(1, FMath::CeilToInt(Cells)) * BeltCellCost;
}

void UCurrencySubsystem::UpdateHud() const
{
	// Fixed key = the line refreshes in place instead of stacking. Big TTL
	// keeps it on screen between balance changes.
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(0xC0FFEE, 3600.f, FColor::Yellow,
			FString::Printf(TEXT("资金: %s"), *FText::AsNumber(Balance).ToString()));
	}
}
