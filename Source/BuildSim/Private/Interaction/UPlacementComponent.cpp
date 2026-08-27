#include "Interaction/UPlacementComponent.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UProgressionSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/SimTypes.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/Data/UBuildingDataAsset.h"

#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Actor.h"
#include "DrawDebugHelpers.h"
#include "InputCoreTypes.h"

/** Cap on recorded drag waypoints; the drag stops adding beyond this. */
static constexpr int32 MaxBeltDragWaypoints = 64;

UPlacementComponent::UPlacementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UPlacementComponent::BeginPlay()
{
	Super::BeginPlay();

	if (const UWorld* World = GetWorld())
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			Sim = GI->GetSubsystem<USimRootSubsystem>();
			if (Sim) Buildings = Sim->GetBuildings();
		}
	}
}

void UPlacementComponent::SelectNone()
{
	Mode = EPlacementMode::None;
	ActiveTool = FGameplayTag::EmptyTag;
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	DragWaypoints.Reset();
	bIsMarqueeing = false;
	PreviewRotation = 0.f;
	OnToolChanged.Broadcast(ActiveTool);
}

void UPlacementComponent::SelectBuilding(FGameplayTag BuildingTag)
{
	Mode = EPlacementMode::PlaceBuilding;
	ActiveTool = BuildingTag;
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	DragWaypoints.Reset();
	bIsMarqueeing = false;
	PreviewRotation = 0.f;
	OnToolChanged.Broadcast(ActiveTool);
}

void UPlacementComponent::SelectBeltTool()
{
	Mode = EPlacementMode::ConnectBelt;
	ActiveTool = FSimGameplayTags::Building_Belt();
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	DragWaypoints.Reset();
	bIsMarqueeing = false;
	PreviewRotation = 0.f;
	OnToolChanged.Broadcast(ActiveTool);
}

void UPlacementComponent::SelectDemolishTool()
{
	Mode = EPlacementMode::Demolish;
	ActiveTool = FGameplayTag::EmptyTag;
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	DragWaypoints.Reset();
	bIsMarqueeing = false;
	PreviewRotation = 0.f;
	OnToolChanged.Broadcast(ActiveTool);
}

bool UPlacementComponent::GetMouseGroundPoint(FVector& OutPoint) const
{
	const APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC) return false;

	// Ray from cursor into the world; intersect with a horizontal plane at Z=0.
	FVector WorldOrigin, WorldDir;
	if (!PC->DeprojectMousePositionToWorld(WorldOrigin, WorldDir)) return false;

	// Plane at Z=0 (ground). t = -Origin.Z / Dir.Z
	if (FMath::IsNearlyZero(WorldDir.Z)) return false;
	const float T = -WorldOrigin.Z / WorldDir.Z;
	if (T < 0.f) return false;
	OutPoint = WorldOrigin + WorldDir * T;
	return true;
}

int32 UPlacementComponent::PickBuildingUnderCursor() const
{
	const APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC || !Buildings) return INDEX_NONE;

	// Brute force: find the closest building within pick radius of the cursor
	// ground point. The skeleton's building count is tiny so a linear scan is
	// fine; swap for a spatial query once the city grows.
	FVector MouseGround;
	if (!GetMouseGroundPoint(MouseGround)) return INDEX_NONE;

	const FVector2D Mouse2D(MouseGround.X, MouseGround.Y);

	int32 BestId = INDEX_NONE;
	float BestDistSq = TNumericLimits<float>::Max();
	for (const FBuildingInstance& B : Buildings->GetAll())
	{
		const float DistSq = FVector2D::DistSquared(Mouse2D, B.Position);
		// Generous pick radius: building radius + extra tolerance so clicking
		// near a building reliably selects it.
		const float PickR = B.Radius + 48.f;
		if (DistSq <= PickR * PickR && DistSq < BestDistSq)
		{
			BestDistSq = DistSq;
			BestId = B.Id;
		}
	}
	return BestId;
}

void UPlacementComponent::HandlePlaceBuilding()
{
	FVector Ground;
	if (!GetMouseGroundPoint(Ground)) return;
	if (!Buildings) return;

	// Progression gate (interaction-layer enforcement only — the sim's Place()
	// stays permissive for dev/test scenarios). The hovered preview already
	// showed the shape; now we refuse to actually place.
	if (Sim && Sim->GetProgression() && !Sim->GetProgression()->IsBuildingUnlocked(ActiveTool))
	{
		UE_LOG(LogTemp, Warning, TEXT("Locked: building %s is not unlocked yet"), *ActiveTool.ToString());
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
			FString::Printf(TEXT("Locked: %s"), *ActiveTool.ToString()));
		return;
	}

	const FVector2D Pos2D(Ground.X, Ground.Y);
	// Place() snaps to the grid internally; the preview rotation is already
	// quantized (only ever advanced in 90-degree steps).
	const int32 NewId = Buildings->Place(ActiveTool, Pos2D, PreviewRotation);
	if (NewId != INDEX_NONE)
	{
		OnPlacementBuildingPlaced.Broadcast(NewId);
	}
}

void UPlacementComponent::HandleBeltPickSource()
{
	if (!Buildings) return;
	// A drag only starts with the cursor over a building (the source).
	const int32 Hovered = PickBuildingUnderCursor();
	if (Hovered != INDEX_NONE)
	{
		bIsDragging = true;
		DragSourceId = Hovered;
		DragWaypoints.Reset();
		UE_LOG(LogTemp, Log, TEXT("Belt drag started: building %d"), Hovered);
	}
}

void UPlacementComponent::HandleBeltPickTarget()
{
	// Mouse-up ends the drag either way; reset all drag state and stay in
	// ConnectBelt mode so the next drag can start immediately.
	if (Sim && Sim->GetLogistics())
	{
		const int32 Hovered = PickBuildingUnderCursor();
		if (Hovered != INDEX_NONE && Hovered != DragSourceId)
		{
			const bool bOk = Sim->GetLogistics()->Connect(DragSourceId, Hovered, DragWaypoints);
			if (bOk)
			{
				// Look up type names for a friendlier log message.
				FString SrcName, DstName;
				if (const FBuildingInstance* S = Buildings->Find(DragSourceId)) SrcName = S->Type.ToString();
				if (const FBuildingInstance* D = Buildings->Find(Hovered))    DstName = D->Type.ToString();
				UE_LOG(LogTemp, Log, TEXT("Belt connected: %s(#%d) -> %s(#%d) with %d waypoint(s). Items flow FROM source TO target."),
					*SrcName, DragSourceId, *DstName, Hovered, DragWaypoints.Num());
			}
			else
			{
				UE_LOG(LogTemp, Warning, TEXT("Belt connect failed (duplicate or invalid)."));
			}
		}
		// Missed or released on the source itself: silently cancel this drag.
	}
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	DragWaypoints.Reset();
}

void UPlacementComponent::UpdateBeltDrag()
{
	if (!Buildings || DragSourceId == INDEX_NONE) return;

	FVector Ground;
	if (!GetMouseGroundPoint(Ground)) return;
	const FVector2D Snapped = UBuildingSubsystem::SnapToGrid(FVector2D(Ground.X, Ground.Y));

	// Record the cell only when the snapped point moved AND the cursor is
	// over open ground — cells over buildings (source/target feet) are never
	// recorded, so the path endpoints stay owned by the port geometry.
	const bool bCellChanged = DragWaypoints.Num() == 0 ||
		!Snapped.Equals(DragWaypoints.Last(), 1.f);
	if (bCellChanged &&
		DragWaypoints.Num() < MaxBeltDragWaypoints &&
		PickBuildingUnderCursor() == INDEX_NONE)
	{
		DragWaypoints.Add(Snapped);
	}

	// Preview polyline: output port -> waypoints -> current snapped cursor.
	FVector2D Prev = Buildings->GetOutputPortWorld(DragSourceId);
	const auto DrawSeg = [&](const FVector2D& Next)
	{
		DrawDebugLine(GetWorld(),
			FVector(Prev.X, Prev.Y, 32.f),
			FVector(Next.X, Next.Y, 32.f),
			FColor::Yellow, false, -1.f, 0, 3.f);
		Prev = Next;
	};
	for (const FVector2D& W : DragWaypoints)
	{
		DrawSeg(W);
	}
	DrawSeg(Snapped);
}

void UPlacementComponent::HandleDemolish()
{
	if (!Buildings) return;
	const int32 Hovered = PickBuildingUnderCursor();
	if (Hovered == INDEX_NONE) return;

	// Remove() asks Logistics to drop touching belt edges itself
	// (ULogisticsSubsystem::OnBuildingRemoved) — no manual cascade here.
	if (Buildings->Remove(Hovered))
	{
		UE_LOG(LogTemp, Log, TEXT("Demolished building %d"), Hovered);
	}
}

void UPlacementComponent::HandleMarqueeStart()
{
	// Begin the rect select at the current cursor ground point. Unsnapped
	// world coords — marquee selection doesn't care about the grid.
	bIsMarqueeing = true;
	MarqueeStart = CursorGroundLocation;
}

TArray<int32> UPlacementComponent::CollectMarqueeHits(FVector2D& OutMin, FVector2D& OutMax) const
{
	// Normalized rect between the press point and the current cursor point.
	const FVector2D Start(MarqueeStart.X, MarqueeStart.Y);
	const FVector2D Cur(CursorGroundLocation.X, CursorGroundLocation.Y);
	OutMin = FVector2D::Min(Start, Cur);
	OutMax = FVector2D::Max(Start, Cur);

	// A building counts when its CENTER point lies inside the rect (edges
	// inclusive) — simple rule, predictable marquee feel.
	TArray<int32> Hits;
	if (Buildings)
	{
		for (const FBuildingInstance& B : Buildings->GetAll())
		{
			if (B.Position.X >= OutMin.X && B.Position.X <= OutMax.X &&
				B.Position.Y >= OutMin.Y && B.Position.Y <= OutMax.Y)
			{
				Hits.Add(B.Id);
			}
		}
	}
	return Hits;
}

void UPlacementComponent::UpdateMarquee()
{
	if (!Buildings) return;

	FVector2D RectMin, RectMax;
	const TArray<int32> Hits = CollectMarqueeHits(RectMin, RectMax);

	// Rect border at Z=32, red, thickness 2 (existing debug-draw style).
	const FVector Corner0(RectMin.X, RectMin.Y, 32.f);
	const FVector Corner1(RectMax.X, RectMin.Y, 32.f);
	const FVector Corner2(RectMax.X, RectMax.Y, 32.f);
	const FVector Corner3(RectMin.X, RectMax.Y, 32.f);
	DrawDebugLine(GetWorld(), Corner0, Corner1, FColor::Red, false, -1.f, 0, 2.f);
	DrawDebugLine(GetWorld(), Corner1, Corner2, FColor::Red, false, -1.f, 0, 2.f);
	DrawDebugLine(GetWorld(), Corner2, Corner3, FColor::Red, false, -1.f, 0, 2.f);
	DrawDebugLine(GetWorld(), Corner3, Corner0, FColor::Red, false, -1.f, 0, 2.f);

	// Red footprint boxes over everything the rect would demolish (same
	// drawing as the single-demolish hover highlight).
	for (const int32 Id : Hits)
	{
		const FBuildingInstance* B = Buildings->Find(Id);
		if (!B) continue;
		const UBuildingDataAsset* Def = Buildings->FindDefinition(B->Type);
		const FVector2D HalfExtent = UBuildingSubsystem::GetFootprintHalfExtent(
			Def ? Def->FootprintCells : FIntPoint(1, 1), B->Rotation);
		DrawDebugBox(GetWorld(),
			FVector(B->Position.X, B->Position.Y, 32.f),
			FVector(HalfExtent.X, HalfExtent.Y, 8.f),
			FColor::Red, false, -1.f, 0, 3.f);
	}
}

void UPlacementComponent::HandleMarqueeEnd()
{
	// Collect ids first, then remove — never mutate while iterating GetAll().
	FVector2D RectMin, RectMax;
	const TArray<int32> Hits = CollectMarqueeHits(RectMin, RectMax);

	int32 Count = 0;
	if (Buildings)
	{
		for (const int32 Id : Hits)
		{
			// Remove() cascades belt cleanup itself (OnBuildingRemoved).
			if (Buildings->Remove(Id))
			{
				++Count;
			}
		}
	}
	// Quiet on empty clicks: only log when something was actually removed.
	if (Count > 0)
	{
		UE_LOG(LogTemp, Log, TEXT("Demolished %d buildings (marquee)."), Count);
	}

	// Clear marquee state; stay in Demolish mode for the next selection.
	bIsMarqueeing = false;
}

void UPlacementComponent::DrawHoverInfo(int32 BuildingId)
{
	if (!Buildings) return;
	const FBuildingInstance* B = Buildings->Find(BuildingId);
	if (!B) return;

	const UBuildingDataAsset* Def = Buildings->FindDefinition(B->Type);

	// Line 1: display name (fall back to the tag) + id.
	FString Name = Def ? Def->DisplayName.ToString() : B->Type.ToString();
	if (Name.IsEmpty()) Name = B->Type.ToString();
	const FString Line1 = FString::Printf(TEXT("%s #%d"), *Name, B->Id);

	// Line 2: buffer contents ("Ore x12 Ingot x3") or "empty".
	FString Line2;
	for (const auto& KVP : B->Buffer)
	{
		// Tag string is "Item.Ore.Iron" — show just the last segment.
		FString TagStr = KVP.Key.ToString();
		int32 DotPos = INDEX_NONE;
		if (TagStr.FindLastChar(TEXT('.'), DotPos) && DotPos + 1 < TagStr.Len())
		{
			TagStr = TagStr.RightChop(DotPos + 1);
		}
		Line2 += FString::Printf(TEXT("%s x%d "), *TagStr, KVP.Value);
	}
	Line2 = Line2.IsEmpty() ? TEXT("empty") : Line2.TrimEnd();

	// Line 3 (factories with recipes only): recipe + progress, or idle.
	FString Line3;
	if (Def && Def->Recipes.Num() > 0)
	{
		if (B->bCrafting)
		{
			const FString RecipeName = B->RecipeId != INDEX_NONE && Def->Recipes[B->RecipeId]
				? Def->Recipes[B->RecipeId]->DisplayName.ToString() : TEXT("?");
			Line3 = FString::Printf(TEXT("%s (%d%%)"), *RecipeName,
				FMath::RoundToInt(B->Progress * 100.f));
		}
		else
		{
			Line3 = TEXT("idle");
		}
	}

	const FString Text = Line3.IsEmpty()
		? FString::Printf(TEXT("%s\n%s"), *Line1, *Line2)
		: FString::Printf(TEXT("%s\n%s\n%s"), *Line1, *Line2, *Line3);

	// Label floats above the building: highlight boxes draw at Z=32 (top ~40),
	// so hover info sits ~40 above that regardless of footprint size.
	const FVector LabelPos(B->Position.X, B->Position.Y, 80.f);
	DrawDebugString(GetWorld(), LabelPos, Text, nullptr, FColor::White, 0.f, true);
}

void UPlacementComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// Always track the cursor ground position so the preview can follow.
	GetMouseGroundPoint(CursorGroundLocation);

	const APlayerController* PC = Cast<APlayerController>(GetOwner());
	if (!PC) return;

	switch (Mode)
	{
		case EPlacementMode::PlaceBuilding:
		{
			// Rotate the preview 90 degrees per R press.
			if (PC->WasInputKeyJustPressed(EKeys::R))
			{
				PreviewRotation = FMath::Fmod(PreviewRotation + 90.f, 360.f);
			}

			// Preview: footprint rectangle snapped to the grid.
			// Green = free, red = an existing footprint overlaps.
			if (Buildings)
			{
				if (const UBuildingDataAsset* Def = Buildings->FindDefinition(ActiveTool))
				{
					const FVector2D SnappedPos = UBuildingSubsystem::SnapToGrid(
						FVector2D(CursorGroundLocation.X, CursorGroundLocation.Y));
					const FVector2D HalfExtent = UBuildingSubsystem::GetFootprintHalfExtent(
						Def->FootprintCells, PreviewRotation);
					const bool bFree = Buildings->IsFootprintFree(
						SnappedPos, Def->FootprintCells, PreviewRotation);
					const FColor PreviewColor = bFree ? FColor::Green : FColor::Red;

					DrawDebugBox(GetWorld(),
						FVector(SnappedPos.X, SnappedPos.Y, 32.f),
						FVector(HalfExtent.X, HalfExtent.Y, 8.f),
						PreviewColor, false, -1.f, 0, 2.f);

					// Heading line along the facing edge so the rotation is
					// visible even for square footprints.
					const float Rad = FMath::DegreesToRadians(PreviewRotation);
					const FVector2D Dir(FMath::Cos(Rad), FMath::Sin(Rad));
					DrawDebugLine(GetWorld(),
						FVector(SnappedPos.X, SnappedPos.Y, 32.f),
						FVector(SnappedPos.X + Dir.X * HalfExtent.X, SnappedPos.Y + Dir.Y * HalfExtent.Y, 32.f),
						PreviewColor, false, -1.f, 0, 2.f);
				}
			}

			// Place on left click.
			if (PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
			{
				HandlePlaceBuilding();
			}
			// Cancel on right click or Esc.
			if (PC->WasInputKeyJustPressed(EKeys::RightMouseButton) ||
				PC->WasInputKeyJustPressed(EKeys::Escape))
			{
				SelectNone();
			}
			break;
		}
		case EPlacementMode::ConnectBelt:
		{
			// Highlight the building under the cursor.
			if (const int32 Hovered = PickBuildingUnderCursor(); Hovered != INDEX_NONE)
			{
				if (const FBuildingInstance* B = Buildings->Find(Hovered))
				{
					DrawDebugBox(GetWorld(),
						FVector(B->Position.X, B->Position.Y, 32.f),
						FVector(B->Radius),
						FColor::Green, false, -1.f, 0, 2.f);
				}
			}

			// While dragging: keep the source highlighted, record waypoints,
			// and draw the polyline preview.
			if (bIsDragging && DragSourceId != INDEX_NONE)
			{
				if (const FBuildingInstance* Src = Buildings->Find(DragSourceId))
				{
					// Highlight source in yellow.
					DrawDebugBox(GetWorld(),
						FVector(Src->Position.X, Src->Position.Y, 32.f),
						FVector(Src->Radius),
						FColor::Yellow, false, -1.f, 0, 3.f);
				}
				UpdateBeltDrag();
			}

			// Press-drag-release model: press on a source starts the drag,
			// release on a target connects (release elsewhere cancels).
			if (PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
			{
				if (!bIsDragging)
				{
					HandleBeltPickSource();
				}
			}
			if (PC->WasInputKeyJustReleased(EKeys::LeftMouseButton))
			{
				if (bIsDragging)
				{
					HandleBeltPickTarget();
				}
			}
			if (PC->WasInputKeyJustPressed(EKeys::RightMouseButton) ||
				PC->WasInputKeyJustPressed(EKeys::Escape))
			{
				// Right-click cancels current drag or exits mode.
				if (bIsDragging)
				{
					bIsDragging = false;
					DragSourceId = INDEX_NONE;
					DragWaypoints.Reset();
				}
				else
				{
					SelectNone();
				}
			}
			break;
		}
		case EPlacementMode::Demolish:
		{
			// Red footprint box over the hovered building.
			if (const int32 Hovered = PickBuildingUnderCursor(); Hovered != INDEX_NONE)
			{
				if (const FBuildingInstance* B = Buildings->Find(Hovered))
				{
					const UBuildingDataAsset* Def = Buildings->FindDefinition(B->Type);
					const FVector2D HalfExtent = UBuildingSubsystem::GetFootprintHalfExtent(
						Def ? Def->FootprintCells : FIntPoint(1, 1), B->Rotation);
					DrawDebugBox(GetWorld(),
						FVector(B->Position.X, B->Position.Y, 32.f),
						FVector(HalfExtent.X, HalfExtent.Y, 8.f),
						FColor::Red, false, -1.f, 0, 3.f);
				}
			}

			// Left press: on a building -> single demolish (unchanged); on
			// empty ground -> start a marquee rect for batch removal.
			if (PC->WasInputKeyJustPressed(EKeys::LeftMouseButton) && !bIsMarqueeing)
			{
				if (PickBuildingUnderCursor() != INDEX_NONE)
				{
					HandleDemolish();
				}
				else
				{
					HandleMarqueeStart();
				}
			}

			// While marqueeing: draw the rect and highlight everything inside.
			if (bIsMarqueeing)
			{
				UpdateMarquee();
			}

			// Release demolishes every building centered inside the rect.
			if (PC->WasInputKeyJustReleased(EKeys::LeftMouseButton) && bIsMarqueeing)
			{
				HandleMarqueeEnd();
			}

			// Right-click / Esc: cancel an active marquee (stay in Demolish
			// mode); otherwise return to None.
			if (PC->WasInputKeyJustPressed(EKeys::RightMouseButton) ||
				PC->WasInputKeyJustPressed(EKeys::Escape))
			{
				if (bIsMarqueeing)
				{
					bIsMarqueeing = false;
				}
				else
				{
					SelectNone();
				}
			}
			break;
		}
		case EPlacementMode::None:
		{
			// Idle hover info: show what's under the cursor so console-driven
			// gameplay finally has visible feedback.
			if (const int32 Hovered = PickBuildingUnderCursor(); Hovered != INDEX_NONE)
			{
				DrawHoverInfo(Hovered);
			}
			break;
		}
		default: break;
	}
}
