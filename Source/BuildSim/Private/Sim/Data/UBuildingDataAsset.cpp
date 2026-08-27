#include "Sim/Data/UBuildingDataAsset.h"

UBuildingDataAsset::UBuildingDataAsset()
{
	Radius = 64.f;
	FootprintCells = FIntPoint(1, 1);
	InputPortLocal = FVector2D(-1.f, -1.f);
	OutputPortLocal = FVector2D(-1.f, -1.f);
	bAutoAssignFirstRecipe = false;
	bIsBelt = false;
	bIsSplitter = false;
	BufferCapacityPerItem = 50;
	MinedPerCycle = 0;
	MineInterval = 1.f;
}
