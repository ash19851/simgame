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
	// Top-down builder: mouse motion must never rotate the camera. The default
	// pawn inherits the engine's Turn/LookUp axis mappings (MouseX/MouseY), so
	// while LMB capture is active a drag would yaw/pitch the view — exactly
	// fighting belt-drag and marquee gestures. Gate it off at the controller.
	SetIgnoreLookInput(true);
}
