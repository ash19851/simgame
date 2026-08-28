#include "Interaction/ABuildSimGameMode.h"
#include "Interaction/ABuildSimPlayerController.h"
#include "Interaction/ABuildSimPawn.h"

ABuildSimGameMode::ABuildSimGameMode()
{
	// Fixed top-down camera pawn + the placement-owning player controller.
	// Nothing else: all interaction lives in UPlacementComponent, all
	// camera motion in ABuildSimPawn.
	DefaultPawnClass = ABuildSimPawn::StaticClass();
	PlayerControllerClass = ABuildSimPlayerController::StaticClass();
}
