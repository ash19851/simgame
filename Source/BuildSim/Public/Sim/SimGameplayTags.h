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

	// Buildings
	static FGameplayTag Building_Miner();
	static FGameplayTag Building_Belt();
	static FGameplayTag Building_Factory();
	static FGameplayTag Building_Splitter();
	static FGameplayTag Building_Sink();

	// Recipes
	static FGameplayTag Recipe_SmeltIron();
};
