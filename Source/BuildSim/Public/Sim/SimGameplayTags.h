#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"

// NOTE: no .generated.h here — this header declares no reflected types
// (no UCLASS/USTRUCT/UENUM), so UHT does not generate a SimGameplayTags.gen.cpp.

/**
 * Central registry of the native gameplay tags used by the skeleton.
 *
 * These are registered in FBuildSimModule::StartupModule via
 * UGameplayTagsManager::AddNativeGameplayTag, which puts them into the runtime
 * tag dictionary. Without this, FGameplayTag::RequestGameplayTag silently
 * returns an empty tag (None) and every Place() call fails — exactly the
 * "unknown building tag None" failure you'd see otherwise.
 *
 * Native tags need no DefaultGameplayTags.ini entry and survive config
 * reloads, which makes them ideal for programmatic/hardcoded identifiers.
 */
struct FSimGameplayTags
{
public:
	/** Registers every tag below into the runtime dictionary. Idempotent. */
	static void Register();

	// Items
	static FGameplayTag Item_Ore_Iron();
	static FGameplayTag Item_Ingot_Iron();
	static FGameplayTag Item_Ore_Copper();
	static FGameplayTag Item_Ingot_Copper();
	static FGameplayTag Item_Part_Gear();
	static FGameplayTag Item_Part_Plate();
	static FGameplayTag Item_Part_Screw();
	static FGameplayTag Item_Part_Wire();
	static FGameplayTag Item_Part_Circuit();
	static FGameplayTag Item_Part_Controller();

	// Buildings
	static FGameplayTag Building_Miner();
	static FGameplayTag Building_MinerCopper();
	static FGameplayTag Building_Belt();
	static FGameplayTag Building_Factory();
	static FGameplayTag Building_Splitter();
	static FGameplayTag Building_Sink();

	// Recipes
	static FGameplayTag Recipe_SmeltIron();
	static FGameplayTag Recipe_SmeltCopper();
	static FGameplayTag Recipe_MakeGear();
	static FGameplayTag Recipe_RollPlate();
	static FGameplayTag Recipe_TwistScrew();
	static FGameplayTag Recipe_DrawWire();
	static FGameplayTag Recipe_PrintCircuit();
	static FGameplayTag Recipe_AssembleController();

	// Milestones
	static FGameplayTag Milestone_IronAge();
	static FGameplayTag Milestone_CopperAge();
	static FGameplayTag Milestone_GearWorks();
	static FGameplayTag Milestone_PartsShop();
	static FGameplayTag Milestone_Electronics();
	static FGameplayTag Milestone_Automation();
};
