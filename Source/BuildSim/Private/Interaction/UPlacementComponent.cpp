#include "Interaction/UPlacementComponent.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/SimTypes.h"
#include "Sim/SimGameplayTags.h"

#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Actor.h"
#include "DrawDebugHelpers.h"
#include "InputCoreTypes.h"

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
	OnToolChanged.Broadcast(ActiveTool);
}

void UPlacementComponent::SelectBuilding(FGameplayTag BuildingTag)
{
	Mode = EPlacementMode::PlaceBuilding;
	ActiveTool = BuildingTag;
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	OnToolChanged.Broadcast(ActiveTool);
}

void UPlacementComponent::SelectBeltTool()
{
	Mode = EPlacementMode::ConnectBelt;
	ActiveTool = FSimGameplayTags::Building_Belt();
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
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

	const FVector2D Pos2D(Ground.X, Ground.Y);
	const int32 NewId = Buildings->Place(ActiveTool, Pos2D);
	if (NewId != INDEX_NONE)
	{
		OnPlacementBuildingPlaced.Broadcast(NewId);
	}
}

void UPlacementComponent::HandleBeltPickSource()
{
	if (!Buildings) return;
	const int32 Hovered = PickBuildingUnderCursor();
	if (Hovered != INDEX_NONE)
	{
		bIsDragging = true;       // reusing bIsDragging as "have a source"
		DragSourceId = Hovered;
		UE_LOG(LogTemp, Log, TEXT("Belt source picked: building %d"), Hovered);
	}
}

void UPlacementComponent::HandleBeltPickTarget()
{
	if (!Sim || !Sim->GetLogistics()) return;
	const int32 Hovered = PickBuildingUnderCursor();
	if (Hovered != INDEX_NONE && Hovered != DragSourceId)
	{
		const bool bOk = Sim->GetLogistics()->Connect(DragSourceId, Hovered);
		if (bOk)
		{
			// Look up type names for a friendlier log message.
			FString SrcName, DstName;
			if (const FBuildingInstance* S = Buildings->Find(DragSourceId)) SrcName = S->Type.ToString();
			if (const FBuildingInstance* D = Buildings->Find(Hovered))    DstName = D->Type.ToString();
			UE_LOG(LogTemp, Log, TEXT("Belt connected: %s(#%d) -> %s(#%d). Items flow FROM source TO target."),
				*SrcName, DragSourceId, *DstName, Hovered);
		}
		else
		{
			UE_LOG(LogTemp, Warning, TEXT("Belt connect failed (duplicate or invalid)."));
		}
	}
	// Reset to allow another connection (stay in connect mode).
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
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
			// Preview: a wireframe sphere at the cursor location.
			DrawDebugSphere(GetWorld(), CursorGroundLocation, 32.f, 8,
				FColor::Cyan, false, -1.f, 0, 1.f);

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

			// If we already picked a source, draw a line from it to the cursor.
			if (bIsDragging && DragSourceId != INDEX_NONE)
			{
				if (const FBuildingInstance* Src = Buildings->Find(DragSourceId))
				{
					// Highlight source in yellow.
					DrawDebugBox(GetWorld(),
						FVector(Src->Position.X, Src->Position.Y, 32.f),
						FVector(Src->Radius),
						FColor::Yellow, false, -1.f, 0, 3.f);
					// Line from source to cursor.
					DrawDebugLine(GetWorld(),
						FVector(Src->Position.X, Src->Position.Y, 32.f),
						CursorGroundLocation, FColor::Yellow, false, -1.f, 0, 3.f);
				}
			}

			// Two-click model: click 1 picks source, click 2 picks target.
			if (PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
			{
				if (!bIsDragging)
				{
					HandleBeltPickSource();
				}
				else
				{
					HandleBeltPickTarget();
				}
			}
			if (PC->WasInputKeyJustPressed(EKeys::RightMouseButton) ||
				PC->WasInputKeyJustPressed(EKeys::Escape))
			{
				// Right-click cancels current selection or exits mode.
				if (bIsDragging)
				{
					bIsDragging = false;
					DragSourceId = INDEX_NONE;
				}
				else
				{
					SelectNone();
				}
			}
			break;
		}
		default: break;
	}
}
