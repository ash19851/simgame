#include "Sim/Data/UBuildingDataAsset.h"

UBuildingDataAsset::UBuildingDataAsset()
{
	Radius = 64.f;
	bAutoAssignFirstRecipe = false;
	bIsBelt = false;
	bIsSplitter = false;
	BufferCapacityPerItem = 50;
	MinedPerCycle = 0;
	MineInterval = 1.f;
}
