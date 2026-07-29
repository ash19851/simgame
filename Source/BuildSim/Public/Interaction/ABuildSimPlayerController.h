#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "ABuildSimPlayerController.generated.h"

class UPlacementComponent;

/**
 * Player controller with the placement/belt-connect state machine attached.
 *
 * The component is created in C++ (PostInitializeProperties) so the player
 * gets interaction for free without any Blueprint setup. The toolbar widget
 * is added in BeginPlay.
 */
UCLASS()
class ABuildSimPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ABuildSimPlayerController();

	UFUNCTION(BlueprintPure, Category = "Sim")
	UPlacementComponent* GetPlacement() const { return Placement; }

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Sim, meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UPlacementComponent> Placement;
};
