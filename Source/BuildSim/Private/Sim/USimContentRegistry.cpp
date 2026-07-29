#include "Sim/USimContentRegistry.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/SimTypes.h"
#include "Sim/UBuildingSubsystem.h"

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
	Miner->DisplayName = FText::FromString(TEXT("Iron Miner"));
	Miner->Radius = 96.f;
	Miner->MinedItem = FSimGameplayTags::Item_Ore_Iron();
	Miner->MinedPerCycle = 2;
	Miner->MineInterval = 0.5f;
	Miner->BufferCapacityPerItem = 50;

	UBuildingDataAsset* Belt = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Belt"));
	Belt->BuildingTag = FSimGameplayTags::Building_Belt();
	Belt->DisplayName = FText::FromString(TEXT("Conveyor Belt"));
	Belt->Radius = 48.f;
	Belt->bIsBelt = true;
	Belt->BufferCapacityPerItem = 30;

	UBuildingDataAsset* Splitter = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Splitter"));
	Splitter->BuildingTag = FSimGameplayTags::Building_Splitter();
	Splitter->DisplayName = FText::FromString(TEXT("Splitter"));
	Splitter->Radius = 64.f;
	Splitter->bIsSplitter = true;
	Splitter->BufferCapacityPerItem = 30;

	UBuildingDataAsset* Sink = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Sink"));
	Sink->BuildingTag = FSimGameplayTags::Building_Sink();
	Sink->DisplayName = FText::FromString(TEXT("Sink"));
	Sink->Radius = 64.f;
	Sink->BufferCapacityPerItem = 1000000;

	URecipeDataAsset* Smelt = NewObject<URecipeDataAsset>(GetTransientPackage(), TEXT("Synth_SmeltIron"));
	Smelt->RecipeTag = FSimGameplayTags::Recipe_SmeltIron();
	Smelt->DisplayName = FText::FromString(TEXT("Smelt Iron"));
	FItemStack In; In.Item = FSimGameplayTags::Item_Ore_Iron(); In.Count = 1;
	Smelt->Inputs.Add(In);
	FRecipeOutput Out; Out.Item = FSimGameplayTags::Item_Ingot_Iron(); Out.Count = 1;
	Smelt->Outputs.Add(Out);
	Smelt->Duration = 1.0f;

	UBuildingDataAsset* Factory = NewObject<UBuildingDataAsset>(GetTransientPackage(), TEXT("Synth_Factory"));
	Factory->BuildingTag = FSimGameplayTags::Building_Factory();
	Factory->DisplayName = FText::FromString(TEXT("Smelter"));
	Factory->Radius = 96.f;
	Factory->BufferCapacityPerItem = 50;
	Factory->bAutoAssignFirstRecipe = true;
	Factory->Recipes.Add(Smelt);

	// Root via registry BEFORE registering with the subsystem.
	RegisterBuilding(Miner);
	RegisterBuilding(Belt);
	RegisterBuilding(Splitter);
	RegisterBuilding(Sink);
	RegisterBuilding(Factory);
	RegisterRecipe(Smelt);

	Buildings->RegisterDefinition(Miner);
	Buildings->RegisterDefinition(Belt);
	Buildings->RegisterDefinition(Splitter);
	Buildings->RegisterDefinition(Sink);
	Buildings->RegisterDefinition(Factory);
}
