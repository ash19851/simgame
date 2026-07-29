#include "Sim/Data/URecipeDataAsset.h"
#include "Sim/SimTypes.h"  // FItemStack

URecipeDataAsset::URecipeDataAsset()
{
	Duration = 1.f;
}

bool URecipeDataAsset::CanStart(const TMap<FGameplayTag, int32>& Buffer) const
{
	for (const FItemStack& In : Inputs)
	{
		const int32* Have = Buffer.Find(In.Item);
		if (!Have || *Have < In.Count) return false;
	}
	return true;
}

void URecipeDataAsset::ConsumeInputs(TMap<FGameplayTag, int32>& Buffer) const
{
	for (const FItemStack& In : Inputs)
	{
		int32& Count = Buffer.FindOrAdd(In.Item);
		Count = FMath::Max(0, Count - In.Count);
	}
}
