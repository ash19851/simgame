#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "ABuildSimPawn.generated.h"

class USceneComponent;
class USpringArmComponent;
class UCameraComponent;

/**
 * Fixed top-down spectator pawn for the builder view.
 *
 * Pure Tick-driven translation (SetActorLocation/AddActorWorldOffset on XY
 * only): no movement component, no gravity, no collision response. WASD /
 * arrow keys pan, the cursor near a viewport edge scrolls, and the mouse
 * wheel steps a discrete orthographic zoom ladder (OrthoWidth = 512 << level).
 *
 * There is NO rotation input — the framing is fixed. Look input is also
 * gated off at the controller (SetIgnoreLookInput) as a second line of
 * defense, so belt-drag and marquee gestures never move the camera.
 */
UCLASS()
class ABuildSimPawn : public APawn
{
	GENERATED_BODY()

public:
	ABuildSimPawn();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

	/** Camera access for console tooling (sim.smoke shot framing). */
	UCameraComponent* GetCamera() const { return Camera; }

private:
	/** Applies WASD/arrow-key and cursor-edge XY translation. */
	void ApplyPanning(float Dt);

	/** Steps the discrete ortho zoom ladder with the mouse wheel (clamped). */
	void ApplyZoom();

	UPROPERTY(VisibleAnywhere, Category = "Sim|Camera")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, Category = "Sim|Camera")
	TObjectPtr<USpringArmComponent> CameraArm;

	UPROPERTY(VisibleAnywhere, Category = "Sim|Camera")
	TObjectPtr<UCameraComponent> Camera;

	/** Discrete ortho zoom level; OrthoWidth = 512 << ZoomLevel. */
	int32 ZoomLevel = 0;
};
