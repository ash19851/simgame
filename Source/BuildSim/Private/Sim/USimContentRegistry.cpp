#include "Sim/USimContentRegistry.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/Data/UMilestoneDataAsset.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/SimTypes.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/UProgressionSubsystem.h"

#include "Engine/GameInstance.h"

TObjectPtr<USimContentRegistry> USimContentRegistry::Instance = nullptr;

USimContentRegistry* USimContentRegistry::Get()
{
	if (!Instance)
	{
		// Create under the transient package and add to the root set so the
		// registry itself can never be GC'd. Its UPROPERTY holdings then keep
		// every registered asset alive.
		Instance = NewObject<USimContentRegistry>(GetTransientPackage(), TEXT("SimContentRegistry"));
		Instance->AddToRoot();
	}
	return Instance;
}

void USimContentRegistry::RegisterBuilding(UBuildingDataAsset* Def)
{
	if (!Def || !Def->BuildingTag.IsValid()) return;
	BuildingDefs.Add(Def->BuildingTag, Def);
}

void USimContentRegistry::RegisterRecipe(URecipeDataAsset* Def)
{
	if (!Def || !Def->RecipeTag.IsValid()) return;
	RecipeDefs.Add(Def->RecipeTag, Def);
}

void USimContentRegistry::RegisterMilestone(UMilestoneDataAsset* Def)
{
	if (!Def || !Def->MilestoneTag.IsValid()) return;
	MilestoneDefs.Add(Def->MilestoneTag, Def);
}

void USimContentRegistry::EnsureSyntheticDefaults(UBuildingSubsystem* Buildings)
{
	if (!Buildings) return;
	// If the subsystem already has the Miner def, everything is registered.
	// We check the subsystem (not this registry) because the registry is a
	// process-wide singleton that survives PIE restarts, while the subsystem
	// is recreated each session and starts empty.
	if (Buildings->FindDefinition(FSimGameplayTags::Building_Miner())) return;

	UBuildingDataAsset* Miner = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Miner"));
	Miner->BuildingTag = FSimGameplayTags::Building_Miner();
	Miner->DisplayName = FText::FromString(TEXT("铁矿机"));
	Miner->Radius = 96.f;
	Miner->FootprintCells = FIntPoint(1, 1);
	Miner->MinedItem = FSimGameplayTags::Item_Ore_Iron();
	Miner->MinedPerCycle = 2;
	Miner->MineInterval = 0.5f;
	Miner->BufferCapacityPerItem = 50;

	UBuildingDataAsset* Belt = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Belt"));
	Belt->BuildingTag = FSimGameplayTags::Building_Belt();
	Belt->DisplayName = FText::FromString(TEXT("传送带"));
	Belt->Radius = 48.f;
	Belt->FootprintCells = FIntPoint(1, 1);
	Belt->bIsBelt = true;
	Belt->BufferCapacityPerItem = 30;

	UBuildingDataAsset* CopperMiner = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_MinerCopper"));
	CopperMiner->BuildingTag = FSimGameplayTags::Building_MinerCopper();
	CopperMiner->DisplayName = FText::FromString(TEXT("铜矿机"));
	CopperMiner->Radius = 96.f;
	CopperMiner->FootprintCells = FIntPoint(1, 1);
	CopperMiner->MinedItem = FSimGameplayTags::Item_Ore_Copper();
	CopperMiner->MinedPerCycle = 2;
	CopperMiner->MineInterval = 0.5f;
	CopperMiner->BufferCapacityPerItem = 50;

	UBuildingDataAsset* Splitter = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Splitter"));
	Splitter->BuildingTag = FSimGameplayTags::Building_Splitter();
	Splitter->DisplayName = FText::FromString(TEXT("分流器"));
	Splitter->Radius = 64.f;
	Splitter->FootprintCells = FIntPoint(1, 1);
	Splitter->bIsSplitter = true;
	Splitter->BufferCapacityPerItem = 30;

	UBuildingDataAsset* Sink = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Sink"));
	Sink->BuildingTag = FSimGameplayTags::Building_Sink();
	Sink->DisplayName = FText::FromString(TEXT("回收站"));
	Sink->Radius = 64.f;
	Sink->FootprintCells = FIntPoint(2, 2);
	Sink->BufferCapacityPerItem = 1000000;

	URecipeDataAsset* Smelt = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_SmeltIron"));
	Smelt->RecipeTag = FSimGameplayTags::Recipe_SmeltIron();
	Smelt->DisplayName = FText::FromString(TEXT("炼铁"));
	FItemStack In; In.Item = FSimGameplayTags::Item_Ore_Iron(); In.Count = 1;
	Smelt->Inputs.Add(In);
	FRecipeOutput Out; Out.Item = FSimGameplayTags::Item_Ingot_Iron(); Out.Count = 1;
	Smelt->Outputs.Add(Out);
	Smelt->Duration = 1.0f;

	URecipeDataAsset* SmeltCopper = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_SmeltCopper"));
	SmeltCopper->RecipeTag = FSimGameplayTags::Recipe_SmeltCopper();
	SmeltCopper->DisplayName = FText::FromString(TEXT("炼铜"));
	FItemStack CuIn; CuIn.Item = FSimGameplayTags::Item_Ore_Copper(); CuIn.Count = 1;
	SmeltCopper->Inputs.Add(CuIn);
	FRecipeOutput CuOut; CuOut.Item = FSimGameplayTags::Item_Ingot_Copper(); CuOut.Count = 1;
	SmeltCopper->Outputs.Add(CuOut);
	SmeltCopper->Duration = 1.0f;

	URecipeDataAsset* MakeGear = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_MakeGear"));
	MakeGear->RecipeTag = FSimGameplayTags::Recipe_MakeGear();
	MakeGear->DisplayName = FText::FromString(TEXT("齿轮加工"));
	FItemStack GearInA; GearInA.Item = FSimGameplayTags::Item_Ingot_Iron(); GearInA.Count = 1;
	FItemStack GearInB; GearInB.Item = FSimGameplayTags::Item_Ingot_Copper(); GearInB.Count = 1;
	MakeGear->Inputs.Add(GearInA);
	MakeGear->Inputs.Add(GearInB);
	FRecipeOutput GearOut; GearOut.Item = FSimGameplayTags::Item_Part_Gear(); GearOut.Count = 1;
	MakeGear->Outputs.Add(GearOut);
	MakeGear->Duration = 2.0f;

	// Phase-9 parts chain recipes. APPENDED after the existing three — the
	// index order [0]=SmeltIron [1]=SmeltCopper [2]=MakeGear is hard-coded
	// by sim.test3 and must never change.
	URecipeDataAsset* RollPlate = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_RollPlate"));
	RollPlate->RecipeTag = FSimGameplayTags::Recipe_RollPlate();
	RollPlate->DisplayName = FText::FromString(TEXT("轧制铁板"));
	FItemStack PlateIn; PlateIn.Item = FSimGameplayTags::Item_Ingot_Iron(); PlateIn.Count = 1;
	RollPlate->Inputs.Add(PlateIn);
	FRecipeOutput PlateOut; PlateOut.Item = FSimGameplayTags::Item_Part_Plate(); PlateOut.Count = 1;
	RollPlate->Outputs.Add(PlateOut);
	RollPlate->Duration = 1.0f;

	URecipeDataAsset* TwistScrew = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_TwistScrew"));
	TwistScrew->RecipeTag = FSimGameplayTags::Recipe_TwistScrew();
	TwistScrew->DisplayName = FText::FromString(TEXT("搓制螺丝"));
	FItemStack ScrewIn; ScrewIn.Item = FSimGameplayTags::Item_Part_Plate(); ScrewIn.Count = 1;
	TwistScrew->Inputs.Add(ScrewIn);
	FRecipeOutput ScrewOut; ScrewOut.Item = FSimGameplayTags::Item_Part_Screw(); ScrewOut.Count = 2;
	TwistScrew->Outputs.Add(ScrewOut);
	TwistScrew->Duration = 1.0f;

	URecipeDataAsset* DrawWire = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_DrawWire"));
	DrawWire->RecipeTag = FSimGameplayTags::Recipe_DrawWire();
	DrawWire->DisplayName = FText::FromString(TEXT("拉制铜线"));
	FItemStack WireIn; WireIn.Item = FSimGameplayTags::Item_Ingot_Copper(); WireIn.Count = 1;
	DrawWire->Inputs.Add(WireIn);
	FRecipeOutput WireOut; WireOut.Item = FSimGameplayTags::Item_Part_Wire(); WireOut.Count = 2;
	DrawWire->Outputs.Add(WireOut);
	DrawWire->Duration = 1.0f;

	URecipeDataAsset* PrintCircuit = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_PrintCircuit"));
	PrintCircuit->RecipeTag = FSimGameplayTags::Recipe_PrintCircuit();
	PrintCircuit->DisplayName = FText::FromString(TEXT("印刷电路板"));
	FItemStack CircuitInA; CircuitInA.Item = FSimGameplayTags::Item_Part_Wire(); CircuitInA.Count = 2;
	FItemStack CircuitInB; CircuitInB.Item = FSimGameplayTags::Item_Part_Plate(); CircuitInB.Count = 1;
	PrintCircuit->Inputs.Add(CircuitInA);
	PrintCircuit->Inputs.Add(CircuitInB);
	FRecipeOutput CircuitOut; CircuitOut.Item = FSimGameplayTags::Item_Part_Circuit(); CircuitOut.Count = 1;
	PrintCircuit->Outputs.Add(CircuitOut);
	PrintCircuit->Duration = 2.0f;

	URecipeDataAsset* AssembleController = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_AssembleController"));
	AssembleController->RecipeTag = FSimGameplayTags::Recipe_AssembleController();
	AssembleController->DisplayName = FText::FromString(TEXT("组装控制器"));
	FItemStack CtrlInA; CtrlInA.Item = FSimGameplayTags::Item_Part_Circuit(); CtrlInA.Count = 1;
	FItemStack CtrlInB; CtrlInB.Item = FSimGameplayTags::Item_Part_Gear(); CtrlInB.Count = 1;
	FItemStack CtrlInC; CtrlInC.Item = FSimGameplayTags::Item_Part_Screw(); CtrlInC.Count = 4;
	AssembleController->Inputs.Add(CtrlInA);
	AssembleController->Inputs.Add(CtrlInB);
	AssembleController->Inputs.Add(CtrlInC);
	FRecipeOutput CtrlOut; CtrlOut.Item = FSimGameplayTags::Item_Part_Controller(); CtrlOut.Count = 1;
	AssembleController->Outputs.Add(CtrlOut);
	AssembleController->Duration = 3.0f;

	UBuildingDataAsset* Factory = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Factory"));
	Factory->BuildingTag = FSimGameplayTags::Building_Factory();
	Factory->DisplayName = FText::FromString(TEXT("冶炼厂"));
	Factory->Radius = 96.f;
	Factory->FootprintCells = FIntPoint(2, 2);
	Factory->BufferCapacityPerItem = 50;
	Factory->bAutoAssignFirstRecipe = true;
	// Order IS the recipe index used by SetRecipe/sim.recipe. Indices 0-2 are
	// frozen (sim.test3 hard-codes them); phase-9 recipes are appended only.
	Factory->Recipes.Add(Smelt);              // [0]
	Factory->Recipes.Add(SmeltCopper);        // [1]
	Factory->Recipes.Add(MakeGear);           // [2]
	Factory->Recipes.Add(RollPlate);          // [3]
	Factory->Recipes.Add(TwistScrew);         // [4]
	Factory->Recipes.Add(DrawWire);           // [5]
	Factory->Recipes.Add(PrintCircuit);       // [6]
	Factory->Recipes.Add(AssembleController); // [7]

	// Root via registry BEFORE registering with the subsystem.
	RegisterBuilding(Miner);
	RegisterBuilding(CopperMiner);
	RegisterBuilding(Belt);
	RegisterBuilding(Splitter);
	RegisterBuilding(Sink);
	RegisterBuilding(Factory);
	RegisterRecipe(Smelt);
	RegisterRecipe(SmeltCopper);
	RegisterRecipe(MakeGear);
	RegisterRecipe(RollPlate);
	RegisterRecipe(TwistScrew);
	RegisterRecipe(DrawWire);
	RegisterRecipe(PrintCircuit);
	RegisterRecipe(AssembleController);

	Buildings->RegisterDefinition(Miner);
	Buildings->RegisterDefinition(CopperMiner);
	Buildings->RegisterDefinition(Belt);
	Buildings->RegisterDefinition(Splitter);
	Buildings->RegisterDefinition(Sink);
	Buildings->RegisterDefinition(Factory);

	// Milestones: rooted here, tracked by the progression subsystem. Like the
	// subsystems (and unlike this process-wide registry singleton), the
	// progression subsystem is recreated each PIE session, so registration
	// must happen every session — safe here because the whole function is
	// guarded by the per-subsystem FindDefinition check above.
	UMilestoneDataAsset* IronAge = NewObject<UMilestoneDataAsset>(GetTransientPackage(), TEXT("Synth_Milestone_IronAge"));
	IronAge->MilestoneTag = FSimGameplayTags::Milestone_IronAge();
	IronAge->DisplayName = FText::FromString(TEXT("铁器时代"));
	IronAge->Description = FText::FromString(TEXT("把第一批铁锭送入回收站"));
	FItemStack NeedIron; NeedIron.Item = FSimGameplayTags::Item_Ingot_Iron(); NeedIron.Count = 20;
	IronAge->Requirements.Add(NeedIron);
	IronAge->UnlockedBuildings.Add(FSimGameplayTags::Building_MinerCopper());
	IronAge->UnlockedRecipes.Add(FSimGameplayTags::Recipe_SmeltCopper());

	UMilestoneDataAsset* CopperAge = NewObject<UMilestoneDataAsset>(GetTransientPackage(), TEXT("Synth_Milestone_CopperAge"));
	CopperAge->MilestoneTag = FSimGameplayTags::Milestone_CopperAge();
	CopperAge->DisplayName = FText::FromString(TEXT("铜器时代"));
	CopperAge->Description = FText::FromString(TEXT("把铜锭送入回收站"));
	FItemStack NeedCopper; NeedCopper.Item = FSimGameplayTags::Item_Ingot_Copper(); NeedCopper.Count = 15;
	CopperAge->Requirements.Add(NeedCopper);
	CopperAge->UnlockedBuildings.Add(FSimGameplayTags::Building_Splitter());
	CopperAge->UnlockedRecipes.Add(FSimGameplayTags::Recipe_MakeGear());

	UMilestoneDataAsset* GearWorks = NewObject<UMilestoneDataAsset>(GetTransientPackage(), TEXT("Synth_Milestone_GearWorks"));
	GearWorks->MilestoneTag = FSimGameplayTags::Milestone_GearWorks();
	GearWorks->DisplayName = FText::FromString(TEXT("齿轮工坊"));
	GearWorks->Description = FText::FromString(TEXT("把齿轮送入回收站"));
	FItemStack NeedGear; NeedGear.Item = FSimGameplayTags::Item_Part_Gear(); NeedGear.Count = 10;
	GearWorks->Requirements.Add(NeedGear);
	GearWorks->UnlockedRecipes.Add(FSimGameplayTags::Recipe_RollPlate());
	GearWorks->UnlockedRecipes.Add(FSimGameplayTags::Recipe_TwistScrew());

	// Phase-9 milestone chain: GearWorks is no longer the end — PartsShop,
	// Electronics and Automation extend it, with Automation as the new final
	// victory milestone.
	UMilestoneDataAsset* PartsShop = NewObject<UMilestoneDataAsset>(GetTransientPackage(), TEXT("Synth_Milestone_PartsShop"));
	PartsShop->MilestoneTag = FSimGameplayTags::Milestone_PartsShop();
	PartsShop->DisplayName = FText::FromString(TEXT("零件工场"));
	PartsShop->Description = FText::FromString(TEXT("把螺丝送入回收站"));
	FItemStack NeedScrew; NeedScrew.Item = FSimGameplayTags::Item_Part_Screw(); NeedScrew.Count = 20;
	PartsShop->Requirements.Add(NeedScrew);
	PartsShop->UnlockedRecipes.Add(FSimGameplayTags::Recipe_DrawWire());
	PartsShop->UnlockedRecipes.Add(FSimGameplayTags::Recipe_PrintCircuit());

	UMilestoneDataAsset* Electronics = NewObject<UMilestoneDataAsset>(GetTransientPackage(), TEXT("Synth_Milestone_Electronics"));
	Electronics->MilestoneTag = FSimGameplayTags::Milestone_Electronics();
	Electronics->DisplayName = FText::FromString(TEXT("电子时代"));
	Electronics->Description = FText::FromString(TEXT("把电路板送入回收站"));
	FItemStack NeedCircuit; NeedCircuit.Item = FSimGameplayTags::Item_Part_Circuit(); NeedCircuit.Count = 10;
	Electronics->Requirements.Add(NeedCircuit);
	Electronics->UnlockedRecipes.Add(FSimGameplayTags::Recipe_AssembleController());

	UMilestoneDataAsset* Automation = NewObject<UMilestoneDataAsset>(GetTransientPackage(), TEXT("Synth_Milestone_Automation"));
	Automation->MilestoneTag = FSimGameplayTags::Milestone_Automation();
	Automation->DisplayName = FText::FromString(TEXT("自动化"));
	Automation->Description = FText::FromString(TEXT("把控制器送入回收站——最终胜利"));
	FItemStack NeedController; NeedController.Item = FSimGameplayTags::Item_Part_Controller(); NeedController.Count = 5;
	Automation->Requirements.Add(NeedController);
	Automation->bIsFinalVictory = true;

	// Registration order defines the goal list order (sim.goals).
	RegisterMilestone(IronAge);
	RegisterMilestone(CopperAge);
	RegisterMilestone(GearWorks);
	RegisterMilestone(PartsShop);
	RegisterMilestone(Electronics);
	RegisterMilestone(Automation);

	if (UGameInstance* GI = Buildings->GetGameInstance())
	{
		if (UProgressionSubsystem* Progression = GI->GetSubsystem<UProgressionSubsystem>())
		{
			Progression->RegisterMilestone(IronAge);
			Progression->RegisterMilestone(CopperAge);
			Progression->RegisterMilestone(GearWorks);
			Progression->RegisterMilestone(PartsShop);
			Progression->RegisterMilestone(Electronics);
			Progression->RegisterMilestone(Automation);
		}
	}
}

FString USimContentRegistry::GetItemDisplayName(FGameplayTag ItemTag)
{
	// UI-facing Chinese names for the content chain. Keep in sync with the
	// recipes/milestones above; unknown tags degrade to the tag's last segment.
	static const TMap<FString, FString> Names = {
		{ TEXT("Item.Ore.Iron"),        TEXT("铁矿石") },
		{ TEXT("Item.Ore.Copper"),      TEXT("铜矿石") },
		{ TEXT("Item.Ingot.Iron"),      TEXT("铁锭") },
		{ TEXT("Item.Ingot.Copper"),    TEXT("铜锭") },
		{ TEXT("Item.Part.Plate"),      TEXT("铁板") },
		{ TEXT("Item.Part.Screw"),      TEXT("螺丝") },
		{ TEXT("Item.Part.Wire"),       TEXT("铜线") },
		{ TEXT("Item.Part.Gear"),       TEXT("齿轮") },
		{ TEXT("Item.Part.Circuit"),    TEXT("电路板") },
		{ TEXT("Item.Part.Controller"), TEXT("控制器") },
	};
	if (const FString* Found = Names.Find(ItemTag.ToString()))
	{
		return *Found;
	}
	FString TagStr = ItemTag.ToString();
	int32 DotPos = INDEX_NONE;
	if (TagStr.FindLastChar(TEXT('.'), DotPos) && DotPos + 1 < TagStr.Len())
	{
		TagStr = TagStr.RightChop(DotPos + 1);
	}
	return TagStr;
}
