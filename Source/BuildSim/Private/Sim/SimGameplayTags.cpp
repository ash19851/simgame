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

	// Buildings
	Add(TEXT("Building.Miner"),    TEXT("Mining building"));
	Add(TEXT("Building.Belt"),     TEXT("Conveyor belt"));
	Add(TEXT("Building.Factory"),  TEXT("Factory / smelter"));
	Add(TEXT("Building.Splitter"), TEXT("Splitter / merger routing node"));
	Add(TEXT("Building.Sink"),      TEXT("Item sink (debug: infinite-capacity drain)"));

	// Recipes
	Add(TEXT("Recipe.SmeltIron"),  TEXT("Smelt iron ore into ingots"));

	UE_LOG(LogSimTags, Log, TEXT("Registered native gameplay tags"));
}

FGameplayTag FSimGameplayTags::Item_Ore_Iron()    { return FGameplayTag::RequestGameplayTag(TEXT("Item.Ore.Iron")); }
FGameplayTag FSimGameplayTags::Item_Ingot_Iron()  { return FGameplayTag::RequestGameplayTag(TEXT("Item.Ingot.Iron")); }
FGameplayTag FSimGameplayTags::Building_Miner()    { return FGameplayTag::RequestGameplayTag(TEXT("Building.Miner")); }
FGameplayTag FSimGameplayTags::Building_Belt()     { return FGameplayTag::RequestGameplayTag(TEXT("Building.Belt")); }
FGameplayTag FSimGameplayTags::Building_Factory()  { return FGameplayTag::RequestGameplayTag(TEXT("Building.Factory")); }
FGameplayTag FSimGameplayTags::Building_Splitter() { return FGameplayTag::RequestGameplayTag(TEXT("Building.Splitter")); }
FGameplayTag FSimGameplayTags::Building_Sink()     { return FGameplayTag::RequestGameplayTag(TEXT("Building.Sink")); }
FGameplayTag FSimGameplayTags::Recipe_SmeltIron() { return FGameplayTag::RequestGameplayTag(TEXT("Recipe.SmeltIron")); }
