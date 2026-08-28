#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GameplayTagContainer.h"
#include "Sim/SimTypes.h"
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
	/** Demolishing: click a building to remove it, or drag on empty ground to marquee-remove many (belts cascade). */
	Demolish UMETA(DisplayName = "Demolish"),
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
 *   SetTool(Belt tag)    -> ConnectBelt mode  (press on A, drag, release on B)
 *
 * Belt drag is captured in one place: mouse-down on a source building
 * starts the drag, every snapped grid cell crossed over open ground is
 * recorded as a waypoint, and mouse-up on a target building calls
 * Connect(source, target, waypoints). While dragging we expose the
 * in-flight source id so a preview can be drawn.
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

	/** Enters belt-connect mode (press A, drag, release on B). */
	UFUNCTION(BlueprintCallable, Category = "Sim|Placement")
	void SelectBeltTool();

	/** Enters demolish mode (click a building to remove it, or drag on empty ground to marquee-remove many). */
	UFUNCTION(BlueprintCallable, Category = "Sim|Placement")
	void SelectDemolishTool();

	/**
	 * Pops the most recent demolish record and restores its buildings and
	 * belts (new ids are assigned; belt items are restored as they were).
	 * Triggered by Z in Demolish mode or the sim.undo console command.
	 */
	UFUNCTION(BlueprintCallable, Category = "Sim|Placement")
	void UndoLastDemolish();

	/** Programmatic demolish: identical semantics to a demolish-mode click on this
	 *  building (undo snapshot + cascade belt removal). Used by sim.smoke. */
	bool DemolishBuilding(int32 BuildingId);

	//~ State queries for the UI / preview
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") EPlacementMode GetMode() const { return Mode; }
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") FGameplayTag GetActiveTool() const { return ActiveTool; }
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") int32 GetDragSourceId() const { return DragSourceId; }
	UFUNCTION(BlueprintPure, Category = "Sim|Placement") bool IsDragging() const { return bIsDragging; }

	/** Current mouse ground position (for preview placement). */
	UFUNCTION(BlueprintPure, Category = "Sim|Placement")
	FVector GetCursorGroundLocation() const { return CursorGroundLocation; }

	/** Current placement rotation in degrees (always one of 0/90/180/270). */
	UFUNCTION(BlueprintPure, Category = "Sim|Placement")
	float GetPreviewRotation() const { return PreviewRotation; }

	UPROPERTY(BlueprintAssignable, Category = "Sim|Placement") FOnToolChanged             OnToolChanged;
	UPROPERTY(BlueprintAssignable, Category = "Sim|Placement") FOnPlacementBuildingPlaced OnPlacementBuildingPlaced;

protected:
	virtual void BeginPlay() override;

private:
	// Input handlers
	void HandlePlaceBuilding();
	void HandleBeltPickSource();   // mouse-down: start drag on hovered source building
	void HandleBeltPickTarget();   // mouse-up: connect to hovered target via DragWaypoints
	void UpdateBeltDrag();         // per-tick while dragging: record waypoints + draw polyline preview
	void HandleDemolish();         // click hit-test: remove hovered building
	void HandleRecipeCycle();      // None-mode click: cycle hovered building to its next unlocked recipe
	// Marquee (batch demolish) handlers
	void HandleMarqueeStart();     // mouse-down on empty ground: begin rect select
	void UpdateMarquee();          // per-tick while marqueeing: draw rect + highlight hits
	void HandleMarqueeEnd();       // mouse-up: remove every building centered in the rect
	/** Normalized rect (press point -> cursor) plus ids of buildings whose center lies inside it (edges inclusive). */
	TArray<int32> CollectMarqueeHits(FVector2D& OutMin, FVector2D& OutMax) const;

	/** Snapshots the given buildings + every belt touching them onto the undo stack (call BEFORE removing). */
	void CaptureDemolishUndo(const TArray<int32>& BuildingIds);
	bool GetMouseGroundPoint(FVector& OutPoint) const;
	int32 PickBuildingUnderCursor() const;

	/** Draws the hover info label (name/buffer/recipe) above a building. */
	void DrawHoverInfo(int32 BuildingId);

	/** Refreshes the fixed-key on-screen toolbar line (phase 19 HUD): the
	 *  hotkey strip plus the currently selected tool in 【】 brackets. */
	void RefreshToolbar();

	UPROPERTY(Transient) USimRootSubsystem* Sim = nullptr;
	UPROPERTY(Transient) UBuildingSubsystem* Buildings = nullptr;

	// State
	EPlacementMode Mode = EPlacementMode::None;
	FGameplayTag   ActiveTool;
	bool  bIsDragging = false;
	int32 DragSourceId = INDEX_NONE;
	/**
	 * Snapped cursor cells recorded while dragging a belt. Cells over any
	 * building are skipped (port geometry owns the path endpoints); capped
	 * at 64 points. Cleared on drag start and end.
	 */
	TArray<FVector2D> DragWaypoints;
	FVector CursorGroundLocation = FVector::ZeroVector;

	/** Marquee (batch demolish) drag: active while LMB is held after pressing on empty ground. */
	bool bIsMarqueeing = false;
	/** Unsnapped ground point where the marquee rect started. Only valid while bIsMarqueeing. */
	FVector MarqueeStart = FVector::ZeroVector;

	//--------------------------------------------------------------------------
	// Demolish undo (snapshot-based). One record = one demolish action
	// (single click or one marquee batch). Buildings are restored via Place
	// with NEW ids; OldIds parallel Buildings for belt endpoint remapping.
	//--------------------------------------------------------------------------
	/** Snapshot of one demolished belt for undo. */
	struct FBeltSnapshot
	{
		int32 OldFrom = INDEX_NONE;
		int32 OldTo = INDEX_NONE;
		/** Full path incl. both ports; passed as Waypoints to Connect (the
		 *  duplicate port endpoints are dropped by BuildBeltPath's dedupe). */
		TArray<FVector2D> Path;
		/** Items, head-first, restored wholesale via RestoreBeltItems. */
		TArray<FBeltItem> Items;
	};
	/** One undo unit: demolished buildings plus every belt that touched them. */
	struct FDemolishUndoRecord
	{
		TArray<FBuildingSaveData> Buildings;
		/** Parallel to Buildings: the ids the buildings had when demolished. */
		TArray<int32> OldIds;
		TArray<FBeltSnapshot> Belts;
	};
	/** Undo depth cap; the oldest record is dropped beyond this. */
	static constexpr int32 MaxDemolishUndoDepth = 8;
	/** LIFO of demolish records. Placing buildings does NOT clear it. */
	TArray<FDemolishUndoRecord> DemolishUndoStack;

	/** Placement rotation cycled by R (0/90/180/270). Passed to Place on click. */
	float PreviewRotation = 0.f;
};
