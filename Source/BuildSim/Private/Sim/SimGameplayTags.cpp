#include "Sim/SimGameplayTags.h"
#include "GameplayTagsManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogSimTags, Log, All);

void FSimGameplayTags::Register()
{
	UGameplayTagsManager& TM = UGameplayTagsManager::Get();

	auto Add = [&TM](const TCHAR* Name, const TCHAR* Comment)
	{
		TM.AddNativeGameplayTag(FName(Name), FString(Comment));
	};

	// Items
	Add(TEXT("Item.Ore.Iron"),     TEXT("Iron ore (mined resource)"));
	Add(TEXT("Item.Ingot.Iron"),   TEXT("Iron ingot (smelted product)"));
	Add(TEXT("Item.Ore.Copper"),   TEXT("Copper ore (mined resource)"));
	Add(TEXT("Item.Ingot.Copper"), TEXT("Copper ingot (smelted product)"));
	Add(TEXT("Item.Part.Gear"),        TEXT("Gear (assembled part)"));
	Add(TEXT("Item.Part.Plate"),       TEXT("Plate (rolled iron part)"));
	Add(TEXT("Item.Part.Screw"),       TEXT("Screw (twisted iron part)"));
	Add(TEXT("Item.Part.Wire"),        TEXT("Wire (drawn copper part)"));
	Add(TEXT("Item.Part.Circuit"),     TEXT("Circuit board (printed part)"));
	Add(TEXT("Item.Part.Controller"),  TEXT("Controller (final assembled part)"));

	// Buildings
	Add(TEXT("Building.Miner"),        TEXT("Mining building"));
	Add(TEXT("Building.MinerCopper"),  TEXT("Copper mining building"));
	Add(TEXT("Building.Belt"),         TEXT("Conveyor belt"));
	Add(TEXT("Building.Factory"),      TEXT("Factory / smelter"));
	Add(TEXT("Building.Splitter"),     TEXT("Splitter / merger routing node"));
	Add(TEXT("Building.Sink"),         TEXT("Item sink (debug: infinite-capacity drain)"));

	// Recipes
	Add(TEXT("Recipe.SmeltIron"),   TEXT("Smelt iron ore into ingots"));
	Add(TEXT("Recipe.SmeltCopper"), TEXT("Smelt copper ore into ingots"));
	Add(TEXT("Recipe.MakeGear"),    TEXT("Assemble iron + copper ingots into a gear"));
	Add(TEXT("Recipe.RollPlate"),         TEXT("Roll an iron ingot into a plate"));
	Add(TEXT("Recipe.TwistScrew"),        TEXT("Twist a plate into screws"));
	Add(TEXT("Recipe.DrawWire"),          TEXT("Draw a copper ingot into wire"));
	Add(TEXT("Recipe.PrintCircuit"),      TEXT("Print a circuit board from wire + plate"));
	Add(TEXT("Recipe.AssembleController"), TEXT("Assemble a controller from circuit + gear + screws"));

	// Milestones
	Add(TEXT("Milestone.IronAge"),     TEXT("Deliver iron ingots to sinks; unlocks copper"));
	Add(TEXT("Milestone.CopperAge"),   TEXT("Deliver copper ingots; unlocks splitter + gears"));
	Add(TEXT("Milestone.GearWorks"),   TEXT("Deliver gears; unlocks plate + screw recipes"));
	Add(TEXT("Milestone.PartsShop"),   TEXT("Deliver screws; unlocks wire + circuit recipes"));
	Add(TEXT("Milestone.Electronics"), TEXT("Deliver circuit boards; unlocks controller recipe"));
	Add(TEXT("Milestone.Automation"),  TEXT("Deliver controllers; final victory"));

	UE_LOG(LogSimTags, Log, TEXT("Registered native gameplay tags"));
}

FGameplayTag FSimGameplayTags::Item_Ore_Iron()      { return FGameplayTag::RequestGameplayTag(TEXT("Item.Ore.Iron")); }
FGameplayTag FSimGameplayTags::Item_Ingot_Iron()    { return FGameplayTag::RequestGameplayTag(TEXT("Item.Ingot.Iron")); }
FGameplayTag FSimGameplayTags::Item_Ore_Copper()    { return FGameplayTag::RequestGameplayTag(TEXT("Item.Ore.Copper")); }
FGameplayTag FSimGameplayTags::Item_Ingot_Copper()  { return FGameplayTag::RequestGameplayTag(TEXT("Item.Ingot.Copper")); }
FGameplayTag FSimGameplayTags::Item_Part_Gear()     { return FGameplayTag::RequestGameplayTag(TEXT("Item.Part.Gear")); }
FGameplayTag FSimGameplayTags::Item_Part_Plate()        { return FGameplayTag::RequestGameplayTag(TEXT("Item.Part.Plate")); }
FGameplayTag FSimGameplayTags::Item_Part_Screw()        { return FGameplayTag::RequestGameplayTag(TEXT("Item.Part.Screw")); }
FGameplayTag FSimGameplayTags::Item_Part_Wire()         { return FGameplayTag::RequestGameplayTag(TEXT("Item.Part.Wire")); }
FGameplayTag FSimGameplayTags::Item_Part_Circuit()      { return FGameplayTag::RequestGameplayTag(TEXT("Item.Part.Circuit")); }
FGameplayTag FSimGameplayTags::Item_Part_Controller()   { return FGameplayTag::RequestGameplayTag(TEXT("Item.Part.Controller")); }
FGameplayTag FSimGameplayTags::Building_Miner()       { return FGameplayTag::RequestGameplayTag(TEXT("Building.Miner")); }
FGameplayTag FSimGameplayTags::Building_MinerCopper() { return FGameplayTag::RequestGameplayTag(TEXT("Building.MinerCopper")); }
FGameplayTag FSimGameplayTags::Building_Belt()        { return FGameplayTag::RequestGameplayTag(TEXT("Building.Belt")); }
FGameplayTag FSimGameplayTags::Building_Factory()     { return FGameplayTag::RequestGameplayTag(TEXT("Building.Factory")); }
FGameplayTag FSimGameplayTags::Building_Splitter()    { return FGameplayTag::RequestGameplayTag(TEXT("Building.Splitter")); }
FGameplayTag FSimGameplayTags::Building_Sink()        { return FGameplayTag::RequestGameplayTag(TEXT("Building.Sink")); }
FGameplayTag FSimGameplayTags::Recipe_SmeltIron()   { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.SmeltIron")); }
FGameplayTag FSimGameplayTags::Recipe_SmeltCopper() { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.SmeltCopper")); }
FGameplayTag FSimGameplayTags::Recipe_MakeGear()    { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.MakeGear")); }
FGameplayTag FSimGameplayTags::Recipe_RollPlate()         { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.RollPlate")); }
FGameplayTag FSimGameplayTags::Recipe_TwistScrew()        { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.TwistScrew")); }
FGameplayTag FSimGameplayTags::Recipe_DrawWire()          { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.DrawWire")); }
FGameplayTag FSimGameplayTags::Recipe_PrintCircuit()      { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.PrintCircuit")); }
FGameplayTag FSimGameplayTags::Recipe_AssembleController() { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.AssembleController")); }
FGameplayTag FSimGameplayTags::Milestone_IronAge()   { return FGameplayTag::RequestGameplayTag(TEXT("Milestone.IronAge")); }
FGameplayTag FSimGameplayTags::Milestone_CopperAge() { return FGameplayTag::RequestGameplayTag(TEXT("Milestone.CopperAge")); }
FGameplayTag FSimGameplayTags::Milestone_GearWorks() { return FGameplayTag::RequestGameplayTag(TEXT("Milestone.GearWorks")); }
FGameplayTag FSimGameplayTags::Milestone_PartsShop()   { return FGameplayTag::RequestGameplayTag(TEXT("Milestone.PartsShop")); }
FGameplayTag FSimGameplayTags::Milestone_Electronics() { return FGameplayTag::RequestGameplayTag(TEXT("Milestone.Electronics")); }
FGameplayTag FSimGameplayTags::Milestone_Automation()  { return FGameplayTag::RequestGameplayTag(TEXT("Milestone.Automation")); }
