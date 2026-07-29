#include "Interaction/ABuildSimPlayerController.h"
#include "Interaction/UPlacementComponent.h"

ABuildSimPlayerController::ABuildSimPlayerController()
{
	Placement = CreateDefaultSubobject<UPlacementComponent>(TEXT("Placement"));
}

void ABuildSimPlayerController::BeginPlay()
{
	Super::BeginPlay();
	// Show the mouse cursor so the player can click the toolbar and the world.
	bShowMouseCursor = true;
	DefaultMouseCursor = EMouseCursor::Crosshairs;
}
