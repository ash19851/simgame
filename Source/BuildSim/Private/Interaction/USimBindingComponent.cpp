// USimBindingComponent.cpp
// Implementation of the sim binding component.

#include "Interaction/USimBindingComponent.h"

#include "Sim/UBuildingSubsystem.h"
#include "Sim/USimRootSubsystem.h"

USimBindingComponent::USimBindingComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void USimBindingComponent::BeginPlay()
{
	Super::BeginPlay();

	if (UWorld* World = GetWorld())
	{
		if (USimRootSubsystem* Root = World->GetSubsystem<USimRootSubsystem>())
		{
			BuildingSubsystem = Root->GetBuildings();
		}
	}

	// Subscribe to building changes so we can forward only our own.
	if (BuildingSubsystem != nullptr)
	{
		BuildingSubsystem->OnBuildingChanged.AddDynamic(this, &USimBindingComponent::HandleBuildingChanged);
	}

	// If we were given a BoundId at spawn time, push the initial snapshot.
	if (BoundId.IsValid() && BuildingSubsystem != nullptr)
	{
		if (const FBuildingInstance* Inst = BuildingSubsystem->FindBuilding(BoundId))
		{
			OnUpdated.Broadcast(*Inst);
		}
	}
}

void USimBindingComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (BuildingSubsystem != nullptr)
	{
		BuildingSubsystem->OnBuildingChanged.RemoveDynamic(this, &USimBindingComponent::HandleBuildingChanged);
	}
	BuildingSubsystem = nullptr;
	Super::EndPlay(EndPlayReason);
}

void USimBindingComponent::Bind(FBuildingId Id)
{
	BoundId = Id;
	if (BuildingSubsystem != nullptr && Id.IsValid())
	{
		if (const FBuildingInstance* Inst = BuildingSubsystem->FindBuilding(Id))
		{
			OnUpdated.Broadcast(*Inst);
		}
	}
}

void USimBindingComponent::Unbind()
{
	BoundId = FBuildingId{};
}

bool USimBindingComponent::GetBoundBuilding(FBuildingInstance& OutBuilding) const
{
	if (!BoundId.IsValid() || BuildingSubsystem == nullptr)
	{
		return false;
	}
	if (const FBuildingInstance* Inst = BuildingSubsystem->FindBuilding(BoundId))
	{
		OutBuilding = *Inst;
		return true;
	}
	return false;
}

void USimBindingComponent::HandleBuildingChanged(const FBuildingInstance& Building)
{
	// Only re-broadcast if this change is for the building we're bound to.
	if (BoundId.IsValid() && Building.Id == BoundId)
	{
		OnUpdated.Broadcast(Building);
	}
}
