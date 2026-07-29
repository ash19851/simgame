#include "Sim/Data/UItemDataAsset.h"

UItemDataAsset::UItemDataAsset()
{
	bIsFluid = false;
}

#if WITH_EDITOR
void UItemDataAsset::PostEditChangeProperty(struct FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);
}
#endif
