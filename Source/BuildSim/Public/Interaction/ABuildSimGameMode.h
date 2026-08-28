#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ABuildSimGameMode.generated.h"

/**
 * Project GameMode: wires the sim's player controller (which owns the
 * UPlacementComponent interaction state machine) and the fixed top-down
 * pawn, so PIE starts with the right camera and working tool input
 * without any Blueprint setup.
 */
UCLASS()
class ABuildSimGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ABuildSimGameMode();
};
