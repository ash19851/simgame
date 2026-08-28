#include "Interaction/AMapBootstrap.h"
#include "Components/SceneComponent.h"

AMapBootstrap::AMapBootstrap()
{
	// Pure data holder: no tick, no visuals. The subsystem reads OreClusters
	// lazily via TActorIterator on first ore query.
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);
}
