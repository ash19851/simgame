#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "UPlacementComponent.generated.h"

class USimRootSubsystem;
class UBuildingSubsystem;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnToolChanged, FGameplayTag, NewTool);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPlacementBuildingPlaced, int32, NewBuildingId);

/** Interaction modes. */
UENUM(BlueprintType)
enum class EPlacementMode : uint8
{
	None        UMETA(DisplayName = "None"),
	/** Placing a building: click ground to drop it. */
	PlaceBuilding UMETA(DisplayName = "Place Building"),
	/** Connecting a belt: click building A, drag, release on building B. */
	ConnectBelt UMETA(DisplayName = "Connect Belt"),
};

/**
 * Player interaction state machine. Lives on the PlayerController.
 *
 * Drives the whole "select tool -> click to build" loop. The presentation
 * layer (preview mesh, toolbar highlight) subscribes to OnToolChanged; the
 * sim layer sees only the final Place/Connect calls. This keeps input
 * handling, sim mutation, and visuals in three separate buckets — exactly
 * the architecture rule we've held to since the skeleton.
 *
 * Tool selection:
 *   SetTool(BuildingTag) -> PlaceBuilding mode (click ground to place that type)
 *   SetTool(Belt tag)    -> ConnectBelt mode  (click A, drag, release on B)
 *
 * Belt drag is captured in one place: mouse-down picks the source building,
 * mouse-up picks the destination. While dragging we expose the in-flight
 * source id so a line preview can be drawn.
 */
UCLASS(ClassGroup = Sim, meta = (BlueprintSpawnableComponent))
class UPlacementComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPlacementComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	//~ Tool selection (called by the toolbar widget)
	UFUNCTION(BlueprintCallable, Category = "Sim|Placement")
	void SelectNone();

	/** Selects a building type to place (click ground to drop). */
	UFUNCTION(BlueprintCallable, Category = "Sim|Placement")
	void SelectBuilding(FGameplayTag BuildingTag);

	/** Enters belt-connect mode (click A, drag, release on B). */
	UFUNCTION(BlueprintCallable, Category = "Sim|Placement")
	void SelectBeltTool();

	//~ State queries for the UI / preview
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") EPlacementMode GetMode() const { return Mode; }
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") FGameplayTag GetActiveTool() const { return ActiveTool; }
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") int32 GetDragSourceId() const { return DragSourceId; }
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") bool IsDragging() const { return bIsDragging; }

	/** Current mouse ground position (for preview placement). */
	UFUNCTION(BlueprintPure, Category = "Sim|Placement")
	FVector GetCursorGroundLocation() const { return CursorGroundLocation; }

	UPROPERTY(BlueprintAssignable, Category = "Sim|Placement") FOnToolChanged             OnToolChanged;
	UPROPERTY(BlueprintAssignable, Category = "Sim|Placement") FOnPlacementBuildingPlaced OnPlacementBuildingPlaced;

protected:
	virtual void BeginPlay() override;

private:
	// Input handlers
	void HandlePlaceBuilding();
	void HandleBeltPickSource();   // first click: pick source building
	void HandleBeltPickTarget();   // second click: pick target & connect
	bool GetMouseGroundPoint(FVector& OutPoint) const;
	int32 PickBuildingUnderCursor() const;

	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;

	// State
	EPlacementMode Mode = EPlacementMode::None;
	FGameplayTag   ActiveTool;
	bool  bIsDragging = false;
	int32 DragSourceId = INDEX_NONE;
	FVector CursorGroundLocation = FVector::ZeroVector;
};
