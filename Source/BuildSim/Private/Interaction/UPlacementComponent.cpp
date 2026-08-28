#include "Interaction/UPlacementComponent.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UProgressionSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/UCurrencySubsystem.h"
#include "Sim/UOreFieldSubsystem.h"
#include "Sim/UEconomySubsystem.h"
#include "Sim/SimTypes.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/USimContentRegistry.h"

#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/Actor.h"
#include "DrawDebugHelpers.h"
#include "InputCoreTypes.h"
#include "Sound/SoundWave.h"
#include "Kismet/GameplayStatics.h"

/** Cap on recorded drag waypoints; the drag stops adding beyond this. */
static constexpr int32 MaxBeltDragWaypoints = 64;

/** Plays a one-shot 2D ui sound from /Game/Art/Audio/S_<Name> (phase 21).
 *  The wavs are synthesized by Tools/gen_audio.py and imported headlessly;
 *  a missing asset warns once and the game just stays silent (same pattern
 *  as the MIC static-cache loaders). */
static void PlayUiSound(UObject* WorldContext, const TCHAR* Name)
{
	static TMap<FName, USoundWave*> Cache;
	const FName Key(Name);
	USoundWave* Snd = nullptr;
	if (USoundWave** Cached = Cache.Find(Key))
	{
		Snd = *Cached;
	}
	else
	{
		Snd = LoadObject<USoundWave>(nullptr,
			*FString::Printf(TEXT("/Game/Art/Audio/S_%s.S_%s"), Name, Name));
		Cache.Add(Key, Snd);
		if (!Snd)
		{
			static bool bWarned = false;
			if (!bWarned)
			{
				bWarned = true;
				UE_LOG(LogTemp, Warning, TEXT("S_%s not found — ui sounds disabled"), Name);
			}
		}
	}
	if (Snd)
	{
		UGameplayStatics::PlaySound2D(WorldContext, Snd);
	}
}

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

	// Initial toolbar line (mode None). Hotkey-driven changes all funnel
	// through the Select* functions, which refresh it themselves.
	RefreshToolbar();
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
	RefreshToolbar();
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
	RefreshToolbar();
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
	RefreshToolbar();

	// One-shot mode hint (transient key, white per spec).
	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::White,
		TEXT("连线:按住左键从源建筑拖到目标(可拐角)"));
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
	RefreshToolbar();

	GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::White,
		TEXT("拆除:点建筑拆单个;空地拖框批量拆;Z 撤销"));
}

void UPlacementComponent::RefreshToolbar()
{
	if (!GEngine) return;

	// Toolbar strip: hotkey -> tool name. Building names come from the
	// building defs (Chinese); belt/demolish entries are fixed text.
	const auto DefName = [this](FGameplayTag Tag) -> FString
	{
		if (Buildings)
		{
			if (const UBuildingDataAsset* Def = Buildings->FindDefinition(Tag))
			{
				FString Name = Def->DisplayName.ToString();
				if (!Name.IsEmpty()) return Name;
			}
		}
		return Tag.ToString();
	};

	FString Current;
	switch (Mode)
	{
		case EPlacementMode::PlaceBuilding: Current = DefName(ActiveTool); break;
		case EPlacementMode::ConnectBelt:   Current = TEXT("连线");        break;
		case EPlacementMode::Demolish:      Current = TEXT("拆除");        break;
		default:                            Current = TEXT("无");          break;
	}

	const FString Line = FString::Printf(TEXT("工具:1%s 2%s 3%s 4%s 5%s 6%s 7连线 8拆除 | 当前:【%s】"),
		*DefName(FSimGameplayTags::Building_Miner()),
		*DefName(FSimGameplayTags::Building_MinerCopper()),
		*DefName(FSimGameplayTags::Building_Belt()),
		*DefName(FSimGameplayTags::Building_Factory()),
		*DefName(FSimGameplayTags::Building_Splitter()),
		*DefName(FSimGameplayTags::Building_Sink()),
		*Current);

	// Same fixed-key persistent pattern as the phase-16 currency line (key
	// differs so the two lines coexist and stack without overwriting).
	GEngine->AddOnScreenDebugMessage(0x70001, 3600.f, FColor::White, Line);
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
			FString::Printf(TEXT("未解锁:%s"), *ActiveTool.ToString()));
		return;
	}

	// Ore-field gate: miners must sit on a matching patch (same
	// interaction-layer-only rule). Cell = snapped world / grid size.
	UOreFieldSubsystem* Ore = Sim ? Sim->GetOreField() : nullptr;
	if (Ore && (ActiveTool == FSimGameplayTags::Building_Miner() ||
	            ActiveTool == FSimGameplayTags::Building_MinerCopper()))
	{
		const EOreType Want = (ActiveTool == FSimGameplayTags::Building_Miner())
			? EOreType::Iron
			: EOreType::Copper;
		const FVector2D Snapped = UBuildingSubsystem::SnapToGrid(FVector2D(Ground.X, Ground.Y));
		const FIntPoint Cell(
			FMath::RoundToInt(Snapped.X / USimRootSubsystem::GridCellSize),
			FMath::RoundToInt(Snapped.Y / USimRootSubsystem::GridCellSize));
		if (!Ore->HasOreAt(Cell, Want))
		{
			UE_LOG(LogTemp, Warning, TEXT("Blocked: %s needs an ore patch at cell (%d,%d)"),
				*ActiveTool.ToString(), Cell.X, Cell.Y);
			GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
				Want == EOreType::Iron ? TEXT("需要铁矿脉") : TEXT("需要铜矿脉"));
			return;
		}
	}

	// Wallet gate: afford-check here, charge after the placement succeeds —
	// a footprint overlap must never eat the player's money.
	UCurrencySubsystem* Currency = Sim ? Sim->GetCurrency() : nullptr;
	const int32 Cost = Currency ? UCurrencySubsystem::BuildingCost(ActiveTool) : 0;
	if (Currency && !Currency->CanAfford(Cost))
	{
		UE_LOG(LogTemp, Warning, TEXT("Blocked: cannot afford %s (cost %d, balance %d)"),
			*ActiveTool.ToString(), Cost, Currency->GetBalance());
		GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
			FString::Printf(TEXT("资金不足(需要 %d)"), Cost));
		return;
	}

	const FVector2D Pos2D(Ground.X, Ground.Y);
	// Place() snaps to the grid internally; the preview rotation is already
	// quantized (only ever advanced in 90-degree steps).
	const int32 NewId = Buildings->Place(ActiveTool, Pos2D, PreviewRotation);
	if (NewId != INDEX_NONE)
	{
		if (Currency) Currency->TrySpend(Cost);
		PlayUiSound(this, TEXT("place"));  // placement "thud" (S_place)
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
			// Belt cost first: the polyline mirrors the path the sim is about
			// to build (output port -> waypoints -> input port). Charge only
			// on success so a duplicate-edge rejection never eats money.
			UCurrencySubsystem* Currency = Sim ? Sim->GetCurrency() : nullptr;
			const int32 Cost = Currency
				? UCurrencySubsystem::BeltConnectCost(
					Buildings->GetOutputPortWorld(DragSourceId),
					Buildings->GetInputPortWorld(Hovered),
					DragWaypoints)
				: 0;
			if (Currency && !Currency->CanAfford(Cost))
			{
				UE_LOG(LogTemp, Warning, TEXT("Blocked: belt costs %d (balance %d)"),
					Cost, Currency->GetBalance());
				GEngine->AddOnScreenDebugMessage(-1, 3.f, FColor::Red,
					FString::Printf(TEXT("资金不足(需要 %d)"), Cost));
			}
			else
			{
				const bool bOk = Sim->GetLogistics()->Connect(DragSourceId, Hovered, DragWaypoints);
				if (bOk)
				{
					if (Currency) Currency->TrySpend(Cost);
					PlayUiSound(this, TEXT("belt"));  // connect "whoosh" (S_belt)

					// Look up type names for a friendlier log message.
					FString SrcName, DstName;
					if (const FBuildingInstance* S = Buildings->Find(DragSourceId)) SrcName = S->Type.ToString();
					if (const FBuildingInstance* D = Buildings->Find(Hovered))    DstName = D->Type.ToString();
					UE_LOG(LogTemp, Log, TEXT("Belt connected: %s(#%d) -> %s(#%d) with %d waypoint(s), cost %d. Items flow FROM source TO target."),
						*SrcName, DragSourceId, *DstName, Hovered, DragWaypoints.Num(), Cost);
				}
				else
				{
					UE_LOG(LogTemp, Warning, TEXT("Belt connect failed (duplicate or invalid)."));
				}
			}
		}
		// Missed or released on the source itself: silently cancel this drag.
	}
	bIsDragging = false;
	DragSourceId = INDEX_NONE;
	DragWaypoints.Reset();
}

void UPlacementComponent::HandleRecipeCycle()
{
	if (!Buildings || !Sim) return;

	const int32 Hovered = PickBuildingUnderCursor();
	if (Hovered == INDEX_NONE) return;
	const FBuildingInstance* B = Buildings->Find(Hovered);
	if (!B) return;

	const UBuildingDataAsset* Def = Buildings->FindDefinition(B->Type);
	// No-recipe buildings (miner/belt/splitter/sink) are a quiet no-op.
	if (!Def || Def->Recipes.Num() == 0) return;

	const int32 Num = Def->Recipes.Num();
	UProgressionSubsystem* Progression = Sim->GetProgression();
	// Scan from the next slot and wrap; the first UNLOCKED recipe wins.
	// (Progression missing = cheat context, treat everything as unlocked.)
	for (int32 Step = 1; Step <= Num; ++Step)
	{
		const int32 Index = (B->RecipeId + Step) % Num;
		const URecipeDataAsset* R = Def->Recipes[Index].Get();
		if (!R || (Progression && !Progression->IsRecipeUnlocked(R->RecipeTag))) continue;

		// Sim layer is permissive by design; the lock was filtered above.
		// Switching recipes resets crafting progress (SetRecipe clears
		// Progress/bCrafting) — that wipe is intentional and expected.
		if (!Buildings->SetRecipe(Hovered, Index)) return;

		PlayUiSound(this, TEXT("recipe"));  // two-tone blip (S_recipe)
		GEngine->AddOnScreenDebugMessage(-1, 2.f, FColor::Cyan,
			FString::Printf(TEXT("配方 → %s"), *R->DisplayName.ToString()));
		UE_LOG(LogTemp, Log, TEXT("Recipe cycled: building %d -> [%d] %s"),
			Hovered, Index, *R->DisplayName.ToString());
		return;
	}
	// Every other recipe is locked (or the building has a single recipe):
	// stay quiet, keep the current selection.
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

bool UPlacementComponent::DemolishBuilding(int32 BuildingId)
{
	// Lazy (re)resolve: programmatic callers (sim.smoke) can reach this
	// component on a frame before BeginPlay has cached the subsystems.
	if (!Buildings)
	{
		if (const UWorld* World = GetWorld())
		{
			if (UGameInstance* GI = World->GetGameInstance())
			{
				Sim = GI->GetSubsystem<USimRootSubsystem>();
				if (Sim) Buildings = Sim->GetBuildings();
			}
		}
	}
	if (!Buildings || BuildingId == INDEX_NONE) return false;

	// No refund by design (v1 asymmetry): demolishing never returns the
	// placement/belt cost, and undo re-placing never re-charges either.
	// Snapshot before the removal so Z can undo it (building + touching belts).
	CaptureDemolishUndo({ BuildingId });

	// Remove() asks Logistics to drop touching belt edges itself
	// (ULogisticsSubsystem::OnBuildingRemoved) — no manual cascade here.
	const bool bRemoved = Buildings->Remove(BuildingId);
	if (bRemoved)
	{
		PlayUiSound(this, TEXT("demolish"));  // single-crunch (S_demolish)
		UE_LOG(LogTemp, Log, TEXT("Demolished building %d"), BuildingId);
	}
	return bRemoved;
}

void UPlacementComponent::HandleDemolish()
{
	if (!Buildings) return;
	const int32 Hovered = PickBuildingUnderCursor();
	if (Hovered == INDEX_NONE) return;
	DemolishBuilding(Hovered);
}

void UPlacementComponent::CaptureDemolishUndo(const TArray<int32>& BuildingIds)
{
	ULogisticsSubsystem* Log = Sim ? Sim->GetLogistics() : nullptr;
	if (!Buildings || !Log || BuildingIds.Num() == 0) return;

	FDemolishUndoRecord Record;

	// Snapshot every building in full (state fields are re-applied on undo).
	for (const int32 Id : BuildingIds)
	{
		const FBuildingInstance* B = Buildings->Find(Id);
		if (!B) continue;
		FBuildingSaveData& S = Record.Buildings.AddDefaulted_GetRef();
		S.Type      = B->Type;
		S.RecipeId  = B->RecipeId;
		S.Position  = B->Position;
		S.Rotation  = B->Rotation;
		S.Progress  = B->Progress;
		S.bCrafting = B->bCrafting;
		S.Buffer    = B->Buffer;
		S.bCountsTowardMilestones = B->bCountsTowardMilestones;
		Record.OldIds.Add(Id);
	}
	if (Record.Buildings.Num() == 0) return;

	// Snapshot every belt touching any of them (Remove cascades those edges).
	// A belt between two hit buildings is captured once, like any other.
	for (const FLink& L : Log->GetLinks())
	{
		if (!BuildingIds.Contains(L.From) && !BuildingIds.Contains(L.To)) continue;
		const FBeltState* Belt = Log->FindBelt(L.From, L.To);
		if (!Belt) continue;
		FBeltSnapshot& Snap = Record.Belts.AddDefaulted_GetRef();
		Snap.OldFrom = L.From;
		Snap.OldTo   = L.To;
		Snap.Path    = Belt->Path;
		Snap.Items   = Belt->Items;
	}

	DemolishUndoStack.Push(MoveTemp(Record));
	if (DemolishUndoStack.Num() > MaxDemolishUndoDepth)
	{
		DemolishUndoStack.RemoveAt(0);  // drop the oldest record
	}
}

void UPlacementComponent::UndoLastDemolish()
{
	if (!Buildings || !Sim || !Sim->GetLogistics())
	{
		UE_LOG(LogTemp, Warning, TEXT("Undo: sim not available"));
		return;
	}
	if (DemolishUndoStack.Num() == 0)
	{
		UE_LOG(LogTemp, Warning, TEXT("Undo: nothing to undo"));
		return;
	}

	const FDemolishUndoRecord Record = DemolishUndoStack.Pop();

	// 1. Re-place buildings. Ids are never reused, so build an old->new map
	//    for the belt pass; occupied spots skip with a warning (partial undo).
	TMap<int32, int32> IdMap;
	for (int32 i = 0; i < Record.Buildings.Num(); ++i)
	{
		const FBuildingSaveData& S = Record.Buildings[i];
		const int32 NewId = Buildings->Place(S.Type, S.Position, S.Rotation);
		if (NewId == INDEX_NONE)
		{
			UE_LOG(LogTemp, Warning,
				TEXT("Undo: %s at (%.0f,%.0f) not restored (spot occupied) — skipped"),
				*S.Type.ToString(), S.Position.X, S.Position.Y);
			continue;
		}
		IdMap.Add(Record.OldIds[i], NewId);

		// Place() creates a fresh instance; overwrite the saved runtime state.
		if (FBuildingInstance* B = Buildings->FindMut(NewId))
		{
			B->RecipeId  = S.RecipeId;
			B->Progress  = S.Progress;
			B->bCrafting = S.bCrafting;
			B->Buffer    = S.Buffer;
			B->bCountsTowardMilestones = S.bCountsTowardMilestones;
		}
	}

	// 2. Reconnect belts whose both endpoints are resolvable. An endpoint is
	//    resolvable when it was re-placed above (old->new map) OR when it was
	//    never demolished at all — a belt from a surviving building into the
	//    demolished set keeps its surviving endpoint id as-is.
	//    The saved Path already starts/ends at the (identical) ports, so
	//    passing it as Waypoints reproduces the exact polyline — duplicate
	//    port points are dropped by BuildBeltPath's 1uu dedupe.
	auto ResolveId = [&](int32 OldId) -> int32
	{
		if (const int32* Mapped = IdMap.Find(OldId)) return *Mapped;
		return Buildings->Find(OldId) ? OldId : INDEX_NONE;
	};
	ULogisticsSubsystem* Log = Sim->GetLogistics();
	int32 RestoredBelts = 0;
	for (const FBeltSnapshot& Snap : Record.Belts)
	{
		const int32 NewFrom = ResolveId(Snap.OldFrom);
		const int32 NewTo   = ResolveId(Snap.OldTo);
		if (NewFrom == INDEX_NONE || NewTo == INDEX_NONE)
		{
			UE_LOG(LogTemp, Warning,
				TEXT("Undo: belt %d->%d not restored (endpoint building missing)"),
				Snap.OldFrom, Snap.OldTo);
			continue;
		}
		if (Log->Connect(NewFrom, NewTo, Snap.Path))
		{
			Log->RestoreBeltItems(NewFrom, NewTo, Snap.Items);
			++RestoredBelts;
		}
	}

	// DataVersion/LinksVersion were bumped by Place/Connect; renderers
	// refresh on their own — no manual version touching here.
	UE_LOG(LogTemp, Log, TEXT("Undo: restored %d/%d buildings, %d/%d belts."),
		IdMap.Num(), Record.Buildings.Num(), RestoredBelts, Record.Belts.Num());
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

	// Snapshot the whole batch as ONE undo unit BEFORE removing anything.
	// Matches the log gate below: no hits -> no record pushed.
	if (Hits.Num() > 0)
	{
		CaptureDemolishUndo(Hits);
	}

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
		PlayUiSound(this, TEXT("demolish"));  // one crunch for the whole batch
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
	FString Line1 = FString::Printf(TEXT("%s #%d"), *Name, B->Id);

	// Rate suffix on the name line: miners show production, sinks show intake
	// (factories carry their rates on line 3 instead).
	{
		UEconomySubsystem* Economy = Sim ? Sim->GetEconomy() : nullptr;
		float OutPerMin = 0.f, InPerMin = 0.f;
		if (Economy && Economy->GetBuildingRates(B->Id, OutPerMin, InPerMin))
		{
			if (Def && Def->MinedItem.IsValid())
			{
				Line1 += FString::Printf(TEXT(" · 出 %.1f/分"), OutPerMin);
			}
			else if (B->Type == FSimGameplayTags::Building_Sink())
			{
				Line1 += FString::Printf(TEXT(" · 入 %.1f/分"), InPerMin);
			}
		}
	}

	// Line 2: buffer contents ("铁矿石 x12 铁锭 x3") or "空".
	FString Line2;
	for (const auto& KVP : B->Buffer)
	{
		Line2 += FString::Printf(TEXT("%s x%d "),
			*USimContentRegistry::GetItemDisplayName(KVP.Key), KVP.Value);
	}
	Line2 = Line2.IsEmpty() ? TEXT("空") : Line2.TrimEnd();

	// Line 3 (factories with recipes only): recipe + progress + rates + state.
	FString Line3;
	if (Def && Def->Recipes.Num() > 0)
	{
		Line3 = B->RecipeId != INDEX_NONE && B->RecipeId < Def->Recipes.Num() && Def->Recipes[B->RecipeId]
			? Def->Recipes[B->RecipeId]->DisplayName.ToString() : TEXT("?");
		if (B->bCrafting)
		{
			Line3 += FString::Printf(TEXT(" %d%%"), FMath::RoundToInt(B->Progress * 100.f));
		}

		UEconomySubsystem* Economy = Sim ? Sim->GetEconomy() : nullptr;
		float OutPerMin = 0.f, InPerMin = 0.f;
		if (Economy && Economy->GetBuildingRates(B->Id, OutPerMin, InPerMin))
		{
			Line3 += FString::Printf(TEXT(" · 出 %.1f/分 入 %.1f/分"), OutPerMin, InPerMin);
		}
		if (Economy)
		{
			Line3 += FString::Printf(TEXT(" · %s"),
				UEconomySubsystem::WorkStateToText(Economy->GetBuildingWorkState(B->Id)));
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

	// Tool hotkeys 1-8, effective in every mode (same entry points as
	// sim.build, so lock enforcement stays in HandlePlaceBuilding).
	{
		FGameplayTag HotkeyTool;
		if      (PC->WasInputKeyJustPressed(EKeys::One))  HotkeyTool = FSimGameplayTags::Building_Miner();
		else if (PC->WasInputKeyJustPressed(EKeys::Two))  HotkeyTool = FSimGameplayTags::Building_MinerCopper();
		else if (PC->WasInputKeyJustPressed(EKeys::Three)) HotkeyTool = FSimGameplayTags::Building_Belt();
		else if (PC->WasInputKeyJustPressed(EKeys::Four)) HotkeyTool = FSimGameplayTags::Building_Factory();
		else if (PC->WasInputKeyJustPressed(EKeys::Five)) HotkeyTool = FSimGameplayTags::Building_Splitter();
		else if (PC->WasInputKeyJustPressed(EKeys::Six))  HotkeyTool = FSimGameplayTags::Building_Sink();

		if (HotkeyTool.IsValid())
		{
			SelectBuilding(HotkeyTool);
			UE_LOG(LogTemp, Log, TEXT("Tool selected: %s"), *HotkeyTool.ToString());
		}
		else if (PC->WasInputKeyJustPressed(EKeys::Seven))
		{
			SelectBeltTool();
			UE_LOG(LogTemp, Log, TEXT("Tool selected: %s"), *FSimGameplayTags::Building_Belt().ToString());
		}
		else if (PC->WasInputKeyJustPressed(EKeys::Eight))
		{
			SelectDemolishTool();
			UE_LOG(LogTemp, Log, TEXT("Tool selected: Demolish"));
		}
	}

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

			// Z undoes the last demolish (single or marquee batch).
			if (PC->WasInputKeyJustPressed(EKeys::Z))
			{
				UndoLastDemolish();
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
			// Left click on a recipe building cycles it to the next unlocked
			// recipe (inspect mode doubles as the recipe selector).
			if (PC->WasInputKeyJustPressed(EKeys::LeftMouseButton))
			{
				HandleRecipeCycle();
			}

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
