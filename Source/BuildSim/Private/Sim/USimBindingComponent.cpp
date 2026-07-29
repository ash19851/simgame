#include "Sim/USimBindingComponent.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"

USimBindingComponent::USimBindingComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USimBindingComponent::SyncFromSim()
{
	if (!Sim)
	{
		if (const UWorld* World = GetWorld())
		{
			if (UGameInstance* GI = World->GetGameInstance())
			{
				Sim = GI->GetSubsystem<USimRootSubsystem>();
			}
		}
	}
	if (!Sim || !Sim->GetBuildings()) return;

	if (const FBuildingInstance* B = Sim->GetBuildings()->Find(BoundId))
	{
		OnUpdated.Broadcast(this, BoundId);
	}
}
