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
	static FGameplayTag BMinerCu() { return FSimGameplayTags::Building_MinerCopper(); }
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
	// Coordinates are multiples of USimRootSubsystem::GridCellSize (128) so
	// they survive Place()'s grid snapping unchanged. Factory footprint is 2x2.
	const int32 MinerId    = Buildings->Place(SimTestTags::BMiner(),    FVector2D(0.f,   0.f));
	const int32 SplitterId = Buildings->Place(SimTestTags::BSplitter(), FVector2D(256.f, 0.f));
	const int32 BeltAId    = Buildings->Place(SimTestTags::BBelt(),     FVector2D(512.f, -128.f));
	const int32 BeltBId    = Buildings->Place(SimTestTags::BBelt(),     FVector2D(512.f, 128.f));
	const int32 FactoryAId = Buildings->Place(SimTestTags::BFactory(),  FVector2D(768.f, -128.f));
	const int32 FactoryBId = Buildings->Place(SimTestTags::BFactory(),  FVector2D(768.f, 128.f));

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
	// Coordinates are multiples of USimRootSubsystem::GridCellSize (128).
	//   Miner(0) -> Belt(1) -> Belt(2) -> Belt(3) -> Belt(4) -> Sink(5)
	const int32 MinerId = Buildings->Place(SimTestTags::BMiner(), FVector2D(0.f,    0.f));
	const int32 B1 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(256.f,  0.f));
	const int32 B2 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(512.f,  0.f));
	const int32 B3 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(768.f,  0.f));
	const int32 B4 = Buildings->Place(SimTestTags::BBelt(),     FVector2D(1024.f, 0.f));
	const int32 SinkId = Buildings->Place(SimTestTags::BSink(), FVector2D(1280.f, 0.f));

	if (MinerId == INDEX_NONE || B1 == INDEX_NONE || B2 == INDEX_NONE
		|| B3 == INDEX_NONE || B4 == INDEX_NONE || SinkId == INDEX_NONE)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunFlowTest: placement failed"));
		return;
	}

	// Isolate the test sink so its deliveries never advance milestones.
	if (FBuildingInstance* SinkInst = Buildings->FindMut(SinkId))
	{
		SinkInst->bCountsTowardMilestones = false;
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

void ASimTestRig::RunMultiMatTest()
{
	if (!Sim)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunMultiMatTest: Sim not available"));
		return;
	}

	UBuildingSubsystem* Buildings = Sim->GetBuildings();
	if (!Buildings) return;

	EnsureSyntheticDefinitions(Buildings);
	Buildings->ClearAll();

	// Multi-material chain: two ore lines merge in a gear factory that needs
	// BOTH ingot types. Direct links (no belt buildings in between):
	//   IronMiner(0)   -> SmelterA(2)  [recipe 0: Smelt Iron]
	//   CopperMiner(1) -> SmelterB(3)  [recipe 1: Smelt Copper]
	//   SmelterA -> GearFactory(4) [recipe 2: Make Gear] <- SmelterB
	//   GearFactory -> Sink(5)
	const int32 IronMinerId   = Buildings->Place(SimTestTags::BMiner(),  FVector2D(0.f,   0.f));
	const int32 CopperMinerId = Buildings->Place(SimTestTags::BMinerCu(), FVector2D(0.f,   256.f));
	const int32 SmelterAId    = Buildings->Place(SimTestTags::BFactory(), FVector2D(256.f, 0.f));
	const int32 SmelterBId    = Buildings->Place(SimTestTags::BFactory(), FVector2D(256.f, 256.f));
	const int32 GearFactId    = Buildings->Place(SimTestTags::BFactory(), FVector2D(512.f, 128.f));
	const int32 SinkId        = Buildings->Place(SimTestTags::BSink(),    FVector2D(768.f, 128.f));

	if (IronMinerId == INDEX_NONE || CopperMinerId == INDEX_NONE || SmelterAId == INDEX_NONE
		|| SmelterBId == INDEX_NONE || GearFactId == INDEX_NONE || SinkId == INDEX_NONE)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunMultiMatTest: placement failed"));
		return;
	}

	// Isolate the test sink so its deliveries never advance milestones
	// (retroactive fix: this rig used to complete GearWorks by itself).
	if (FBuildingInstance* SinkInst = Buildings->FindMut(SinkId))
	{
		SinkInst->bCountsTowardMilestones = false;
	}

	// Recipe indices follow the Factory def's Recipes array order
	// [0]=SmeltIron [1]=SmeltCopper [2]=MakeGear.
	Buildings->SetRecipe(SmelterAId, 0);
	Buildings->SetRecipe(SmelterBId, 1);
	Buildings->SetRecipe(GearFactId, 2);

	ULogisticsSubsystem* Log = Sim->GetLogistics();
	Log->Connect(IronMinerId, SmelterAId);
	Log->Connect(CopperMinerId, SmelterBId);
	Log->Connect(SmelterAId, GearFactId);
	Log->Connect(SmelterBId, GearFactId);
	Log->Connect(GearFactId, SinkId);

	Sim->SetSpeed(1.f);
	Sim->SetPaused(false);

	UE_LOG(LogSimTest, Log,
		TEXT("Multi-material test built: IronMiner(%d)->SmelterA(%d) + CopperMiner(%d)->SmelterB(%d)")
		TEXT(" -> GearFactory(%d, needs BOTH ingots) -> Sink(%d). Try: sim.stats | sim.validate"),
		IronMinerId, SmelterAId, CopperMinerId, SmelterBId, GearFactId, SinkId);
}

void ASimTestRig::RunFullChainTest()
{
	if (!Sim)
	{
		UE_LOG(LogSimTest, Error, TEXT("RunFullChainTest: Sim not available"));
		return;
	}

	UBuildingSubsystem* Buildings = Sim->GetBuildings();
	if (!Buildings) return;

	EnsureSyntheticDefinitions(Buildings);
	Buildings->ClearAll();

	// Full phase-9 parts chain, every factory on the grid, straight links:
	//   IronMiner -> SplitOre -+-> SmeltIronA [r0] -> PlateF [r3] -> SplitPlate -+-> ScrewF [r4] ------+
	//                          |                                                 +-> CircuitF [r6] --+    |
	//   CopperMiner -> SmeltCopper [r1] -> SplitCu -+-> WireF [r5] -------------^                     |    v
	//                                              +-> GearF [r2] <--- SmeltIronB [r0] <- SplitOre   |   ControllerF [r7] -> Sink
	//                                                                                   GearF -------------------->^
	// Factories consume their inputs forever (even when their output buffer is
	// full), so diverging producers MUST use RoundRobin splitters — relying on
	// backpressure would starve the second branch.
	const int32 IronMinerId  = Buildings->Place(SimTestTags::BMiner(),   FVector2D(0.f,    0.f));
	const int32 SplitOreId   = Buildings->Place(SimTestTags::BSplitter(),FVector2D(256.f,  0.f));
	const int32 SmeltIronAId = Buildings->Place(SimTestTags::BFactory(), FVector2D(640.f,  0.f));
	const int32 PlateFactId  = Buildings->Place(SimTestTags::BFactory(), FVector2D(1024.f, 0.f));
	const int32 SplitPlateId = Buildings->Place(SimTestTags::BSplitter(),FVector2D(1280.f, 0.f));
	const int32 ScrewFactId  = Buildings->Place(SimTestTags::BFactory(), FVector2D(1536.f, 0.f));

	const int32 CopperMinerId = Buildings->Place(SimTestTags::BMinerCu(), FVector2D(0.f,   512.f));
	const int32 SmeltCopperId = Buildings->Place(SimTestTags::BFactory(), FVector2D(256.f, 512.f));
	const int32 SplitCuId     = Buildings->Place(SimTestTags::BSplitter(),FVector2D(640.f, 512.f));
	const int32 WireFactId    = Buildings->Place(SimTestTags::BFactory(), FVector2D(896.f, 512.f));

	const int32 SmeltIronBId = Buildings->Place(SimTestTags::BFactory(), FVector2D(256.f, 1024.f));
	const int32 GearFactId   = Buildings->Place(SimTestTags::BFactory(), FVector2D(512.f, 1024.f));

	const int32 CircuitFactId     = Buildings->Place(SimTestTags::BFactory(), FVector2D(1536.f, 512.f));
	const int32 ControllerFactId  = Buildings->Place(SimTestTags::BFactory(), FVector2D(1792.f, 256.f));
	const int32 SinkId            = Buildings->Place(SimTestTags::BSink(),    FVector2D(2048.f, 256.f));

	const int32 AllIds[] = { IronMinerId, SplitOreId, SmeltIronAId, PlateFactId, SplitPlateId, ScrewFactId,
		CopperMinerId, SmeltCopperId, SplitCuId, WireFactId, SmeltIronBId, GearFactId,
		CircuitFactId, ControllerFactId, SinkId };
	for (const int32 Id : AllIds)
	{
		if (Id == INDEX_NONE)
		{
			UE_LOG(LogSimTest, Error, TEXT("RunFullChainTest: placement failed"));
			return;
		}
	}

	// Recipe indices follow the Factory def's Recipes array order:
	// [0]=SmeltIron [1]=SmeltCopper [2]=MakeGear [3]=RollPlate [4]=TwistScrew
	// [5]=DrawWire [6]=PrintCircuit [7]=AssembleController.
	Buildings->SetRecipe(SmeltIronAId,    0);
	Buildings->SetRecipe(SmeltIronBId,    0);
	Buildings->SetRecipe(SmeltCopperId,   1);
	Buildings->SetRecipe(GearFactId,      2);
	Buildings->SetRecipe(PlateFactId,     3);
	Buildings->SetRecipe(ScrewFactId,     4);
	Buildings->SetRecipe(WireFactId,      5);
	Buildings->SetRecipe(CircuitFactId,   6);
	Buildings->SetRecipe(ControllerFactId,7);

	// All three splitters default to RoundRobin (set explicitly, test1 style).
	for (const int32 SplitId : { SplitOreId, SplitPlateId, SplitCuId })
	{
		if (FBuildingInstance* Sp = Buildings->FindMut(SplitId))
		{
			Sp->SplitterMode = ESplitterMode::Splitter;
			Sp->SplitterStrategy = ESplitterStrategy::RoundRobin;
			Sp->NextOutputIndex = 0;
		}
	}

	// Isolate the test sink so its deliveries never advance milestones.
	if (FBuildingInstance* SinkInst = Buildings->FindMut(SinkId))
	{
		SinkInst->bCountsTowardMilestones = false;
	}

	ULogisticsSubsystem* Log = Sim->GetLogistics();
	Log->Connect(IronMinerId, SplitOreId);
	Log->Connect(SplitOreId, SmeltIronAId);
	Log->Connect(SplitOreId, SmeltIronBId);
	Log->Connect(SmeltIronAId, PlateFactId);
	Log->Connect(PlateFactId, SplitPlateId);
	Log->Connect(SplitPlateId, ScrewFactId);
	Log->Connect(SplitPlateId, CircuitFactId);
	Log->Connect(CopperMinerId, SmeltCopperId);
	Log->Connect(SmeltCopperId, SplitCuId);
	Log->Connect(SplitCuId, WireFactId);
	Log->Connect(SplitCuId, GearFactId);
	Log->Connect(SmeltIronBId, GearFactId);
	Log->Connect(WireFactId, CircuitFactId);
	Log->Connect(ScrewFactId, ControllerFactId);
	Log->Connect(GearFactId, ControllerFactId);
	Log->Connect(CircuitFactId, ControllerFactId);
	Log->Connect(ControllerFactId, SinkId);

	Sim->SetSpeed(1.f);
	Sim->SetPaused(false);

	UE_LOG(LogSimTest, Log,
		TEXT("Full chain test built: ores -> ingots -> plate/screw + wire + gear -> CircuitFactory(%d)")
		TEXT(" -> ControllerFactory(%d, circuit+gear+4x screw) -> Sink(%d, milestone-isolated). Try: sim.stats | sim.validate | sim.goals"),
		CircuitFactId, ControllerFactId, SinkId);
}
