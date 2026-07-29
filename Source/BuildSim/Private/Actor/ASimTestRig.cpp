#include "Actor/ASimTestRig.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/UEconomySubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/USimContentRegistry.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/Data/UItemDataAsset.h"

DEFINE_LOG_CATEGORY_STATIC(LogSimTest, Log, All);

// Tag accessors live in FSimGameplayTags and return tags that were registered
// as native in FBuildSimModule::StartupModule, so these are always valid.
namespace SimTestTags
{
	static FGameplayTag Ore()      { return FSimGameplayTags::Item_Ore_Iron(); }
	static FGameplayTag Ingot()    { return FSimGameplayTags::Item_Ingot_Iron(); }
	static FGameplayTag BMiner()   { return FSimGameplayTags::Building_Miner(); }
	static FGameplayTag BBelt()    { return FSimGameplayTags::Building_Belt(); }
	static FGameplayTag BFactory() { return FSimGameplayTags::Building_Factory(); }
	static FGameplayTag BSplitter(){ return FSimGameplayTags::Building_Splitter(); }
	static FGameplayTag BSink()    { return FGameplayTag::RequestGameplayTag(TEXT("Building.Sink")); }
	static FGameplayTag RSmelt()   { return FSimGameplayTags::Recipe_SmeltIron(); }
}

// Synthetic defaults are owned by USimContentRegistry::EnsureSyntheticDefaults.
// Test scenarios just call it to make sure placement works, then build their
// specific topology.
static void EnsureSyntheticDefinitions(UBuildingSubsystem* Buildings)
{
	USimContentRegistry::Get()->EnsureSyntheticDefaults(Buildings);
}

ASimTestRig::ASimTestRig()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ASimTestRig::BeginPlay()
{
	Super::BeginPlay();
	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Sim = GI->GetSubsystem<USimRootSubsystem>();
		}
	}
}

void ASimTestRig::RunTest()
{
	if (!Sim)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunTest: Sim not available (no GameInstance subsystem?)"));
		return;
	}

	UBuildingSubsystem* Buildings = Sim->GetBuildings();
	if (!Buildings)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunTest: Buildings subsystem missing"));
		return;
	}

	EnsureSyntheticDefinitions(Buildings);
	Buildings->ClearAll();

	// Splitter scenario: one Miner feeds a Splitter that routes to TWO
	// independent factory lines. With RoundRobin routing the two factories
	// should receive roughly equal ore — that's what sim.stats should show
	// once both belts saturate.
	//
	//   Miner(0) -> Splitter(1) -+-> Belt(2) -> Factory(3)
	//                            |
	//                            +-> Belt(4) -> Factory(5)
	const int32 MinerId    = Buildings->Place(SimTestTags::BMiner(),    FVector2D(0.f,    0.f));
	const int32 SplitterId = Buildings->Place(SimTestTags::BSplitter(), FVector2D(220.f,  0.f));
	const int32 BeltAId    = Buildings->Place(SimTestTags::BBelt(),     FVector2D(440.f, -150.f));
	const int32 BeltBId    = Buildings->Place(SimTestTags::BBelt(),     FVector2D(440.f,  150.f));
	const int32 FactoryAId = Buildings->Place(SimTestTags::BFactory(),  FVector2D(660.f, -150.f));
	const int32 FactoryBId = Buildings->Place(SimTestTags::BFactory(),  FVector2D(660.f,  150.f));

	if (MinerId == INDEX_NONE || SplitterId == INDEX_NONE || BeltAId == INDEX_NONE
		|| BeltBId == INDEX_NONE || FactoryAId == INDEX_NONE || FactoryBId == INDEX_NONE)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunTest: placement failed"));
		return;
	}

	// Configure the splitter: default is RoundRobin (set explicitly here).
	if (FBuildingInstance* Sp = Buildings->FindMut(SplitterId))
	{
		Sp->SplitterMode = ESplitterMode::Splitter;
		Sp->SplitterStrategy = ESplitterStrategy::RoundRobin;
		Sp->NextOutputIndex = 0;
	}

	ULogisticsSubsystem* Log = Sim->GetLogistics();
	Log->Connect(MinerId, SplitterId);
	Log->Connect(SplitterId, BeltAId);   // link order matters for Priority
	Log->Connect(SplitterId, BeltBId);
	Log->Connect(BeltAId, FactoryAId);
	Log->Connect(BeltBId, FactoryBId);

	Sim->SetSpeed(1.f);
	Sim->SetPaused(false);

	UE_LOG(LogSimTest, Log,
		TEXT("Splitter test built: Miner(%d)->Splitter(%d) -> BeltA(%d)->FactoryA(%d)")
		TEXT("                               -> BeltB(%d)->FactoryB(%d). RoundRobin. Try: sim.stats | sim.speed 5"),
		MinerId, SplitterId, BeltAId, FactoryAId, BeltBId, FactoryBId);
}

void ASimTestRig::RunFlowTest()
{
	if (!Sim)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunFlowTest: Sim not available"));
		return;
	}

	UBuildingSubsystem* Buildings = Sim->GetBuildings();
	if (!Buildings) return;

	EnsureSyntheticDefinitions(Buildings);
	Buildings->ClearAll();

	// Long chain that never backs up: Sink has effectively infinite capacity.
	//   Miner(0) -> Belt(1) -> Belt(2) -> Belt(3) -> Belt(4) -> Sink(5)
	const int32 MinerId = Buildings->Place(SimTestTags::BMiner(), FVector2D(0.f,    0.f));
	const int32 B1 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(220.f,  0.f));
	const int32 B2 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(440.f,  0.f));
	const int32 B3 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(660.f,  0.f));
	const int32 B4 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(880.f,  0.f));
	const int32 SinkId = Buildings->Place(SimTestTags::BSink(), FVector2D(1100.f, 0.f));

	if (MinerId == INDEX_NONE || B1 == INDEX_NONE || B2 == INDEX_NONE
		|| B3 == INDEX_NONE || B4 == INDEX_NONE || SinkId == INDEX_NONE)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunFlowTest: placement failed"));
		return;
	}

	ULogisticsSubsystem* Log = Sim->GetLogistics();
	Log->Connect(MinerId, B1);
	Log->Connect(B1, B2);
	Log->Connect(B2, B3);
	Log->Connect(B3, B4);
	Log->Connect(B4, SinkId);

	Sim->SetSpeed(1.f);
	Sim->SetPaused(false);

	UE_LOG(LogSimTest, Log,
		TEXT("Flow test built: Miner(%d)->Belt(%d)->Belt(%d)->Belt(%d)->Belt(%d)->Sink(%d). "
			 "Sink never fills, so items keep flowing. Try: sim.stats | sim.speed 2"),
		MinerId, B1, B2, B3, B4, SinkId);
}
