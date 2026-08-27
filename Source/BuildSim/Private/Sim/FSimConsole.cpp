#include "Sim/FSimConsole.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/USimSaveGame.h"
#include "Sim/UProgressionSubsystem.h"
#include "Sim/SimTypes.h"
#include "Sim/Data/UBuildingDataAsset.h"
#include "Sim/SimGameplayTags.h"
#include "Sim/USimContentRegistry.h"
#include "Actor/ASimTestRig.h"
#include "Actor/ABeltRenderer.h"
#include "Actor/ABuildingRenderer.h"
#include "Interaction/UPlacementComponent.h"

#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"

DEFINE_LOG_CATEGORY_STATIC(LogSimConsole, Log, All);
DEFINE_LOG_CATEGORY_STATIC(LogSimFramework, Log, All);  // category for sim.* user-facing logs

TArray<TPair<FName, IConsoleObject*>> FSimConsole::RegisteredHandles;

static USimRootSubsystem* GetSim()
{
	if (GWorld)
	{
		if (UGameInstance* GI = GWorld->GetGameInstance())
		{
			return GI->GetSubsystem<USimRootSubsystem>();
		}
	}
	return nullptr;
}

void FSimConsole::Register()
{
	auto AddCmd = [](const TCHAR* Name, const TCHAR* Help, FConsoleCommandWithArgsDelegate Delegate)
	{
		IConsoleCommand* Cmd = IConsoleManager::Get().RegisterConsoleCommand(Name, Help, MoveTemp(Delegate), ECVF_Default);
		RegisteredHandles.Add(TPair<FName, IConsoleObject*>(FName(Name), Cmd));
	};

	AddCmd(TEXT("sim.test"),    TEXT("Build the demo Miner->Belt->Factory line"),                  FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Test));
	AddCmd(TEXT("sim.test2"),   TEXT("Build a continuous-flow line (Miner->Belt*4->Sink)"),         FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Test2));
	AddCmd(TEXT("sim.test3"),   TEXT("Build a multi-material line (Iron+Copper miners -> smelters -> gear factory -> sink)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Test3));
	AddCmd(TEXT("sim.test4"),   TEXT("Build the full parts chain (ores -> ingots -> plates/screws/wire/gears -> circuits -> controllers -> sink)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Test4));
	AddCmd(TEXT("sim.play"),    TEXT("Enable player interaction (placement + toolbar + renderers)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Play));
	AddCmd(TEXT("sim.build"),   TEXT("sim.build <miner|minercopper|belt|factory|splitter|sink|none|connect|demolish>"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Build));
	AddCmd(TEXT("sim.speed"),   TEXT("sim.speed <float>  set sim speed (0..20)"),                  FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Speed));
	AddCmd(TEXT("sim.pause"),   TEXT("Pause the simulation"),                                      FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Pause));
	AddCmd(TEXT("sim.unpause"), TEXT("Resume the simulation"),                                     FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Unpause));
	AddCmd(TEXT("sim.step"),    TEXT("sim.step <n>  advance n fixed steps (regardless of pause)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Step));
	AddCmd(TEXT("sim.stats"),   TEXT("Print building counts and buffers"),                         FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Stats));
	AddCmd(TEXT("sim.save"),    TEXT("sim.save <slot>  save to slot (default 0)"),                 FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Save));
	AddCmd(TEXT("sim.load"),    TEXT("sim.load <slot>  load from slot (default 0)"),               FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Load));
	AddCmd(TEXT("sim.validate"), TEXT("Validate sim invariants: grid alignment, belt item order/spacing/range, belt path endpoints/length"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Validate));
	AddCmd(TEXT("sim.recipe"),  TEXT("sim.recipe <id> <index>  set recipe; without index lists the building's recipes"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Recipe));
	AddCmd(TEXT("sim.goals"),   TEXT("List milestones and delivery progress"),                     FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Goals));
	AddCmd(TEXT("sim.unlockall"), TEXT("Unlock all buildings and recipes (cheat)"),                FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_UnlockAll));
}

void FSimConsole::Unregister()
{
	for (const TPair<FName, IConsoleObject*>& H : RegisteredHandles)
	{
		IConsoleManager::Get().UnregisterConsoleObject(H.Value);
	}
	RegisteredHandles.Reset();
}

void FSimConsole::Cmd_Test(const TArray<FString>& Args)
{
	EnsureTestRigAndRenderer(/*Scenario=*/1);
}

void FSimConsole::Cmd_Test2(const TArray<FString>& Args)
{
	EnsureTestRigAndRenderer(/*Scenario=*/2);
}

void FSimConsole::Cmd_Test3(const TArray<FString>& Args)
{
	EnsureTestRigAndRenderer(/*Scenario=*/3);
}

void FSimConsole::Cmd_Test4(const TArray<FString>& Args)
{
	EnsureTestRigAndRenderer(/*Scenario=*/4);
}

void FSimConsole::EnsureTestRigAndRenderer(int32 Scenario)
{
	if (!GWorld) return;
	if (UGameInstance* GI = GWorld->GetGameInstance())
	{
		ASimTestRig* Rig = nullptr;
		for (TActorIterator<ASimTestRig> It(GWorld); It; ++It) { Rig = *It; break; }
		if (!Rig)
		{
			FActorSpawnParameters P;
			P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			Rig = GWorld->SpawnActor<ASimTestRig>(ASimTestRig::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, P);
		}
		if (Rig)
		{
			switch (Scenario)
			{
				case 4:  Rig->RunFullChainTest(); break;
				case 3:  Rig->RunMultiMatTest();  break;
				case 2:  Rig->RunFlowTest();      break;
				default: Rig->RunTest();          break;
			}
		}

		// Ensure a belt renderer exists so the player can SEE items flow.
		bool bHasRenderer = false;
		for (TActorIterator<AActor> It(GWorld, ABeltRenderer::StaticClass()); It; ++It) { bHasRenderer = true; break; }
		if (!bHasRenderer)
		{
			FActorSpawnParameters P;
			P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			GWorld->SpawnActor<ABeltRenderer>(ABeltRenderer::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, P);
		}
	}
}

void FSimConsole::Cmd_Speed(const TArray<FString>& Args)
{
	if (USimRootSubsystem* Sim = GetSim())
	{
		float S = 1.f;
		if (Args.Num() > 0) S = FCString::Atof(*Args[0]);
		Sim->SetSpeed(S);
		UE_LOG(LogSimConsole, Log, TEXT("speed = %.2f"), Sim->GetSpeed());
	}
}

void FSimConsole::Cmd_Play(const TArray<FString>& Args)
{
	if (!GWorld) { UE_LOG(LogSimConsole, Warning, TEXT("no world")); return; }

	// Ensure synthetic building defs are registered so placement works without
	// running sim.test first.
	if (USimRootSubsystem* Sim = GetSim())
	{
		if (UBuildingSubsystem* B = Sim->GetBuildings())
		{
			USimContentRegistry::Get()->EnsureSyntheticDefaults(B);
		}
	}

	// Ensure both renderers exist so placed buildings and belt items are visible.
	auto EnsureRenderer = [](TSubclassOf<AActor> Class) -> AActor*
	{
		for (TActorIterator<AActor> It(GWorld, Class); It; ++It) return *It;
		FActorSpawnParameters P;
		P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		return GWorld->SpawnActor<AActor>(Class, FVector::ZeroVector, FRotator::ZeroRotator, P);
	};
	EnsureRenderer(ABeltRenderer::StaticClass());
	EnsureRenderer(ABuildingRenderer::StaticClass());

	// Attach a placement component to the player controller if not already.
	if (APlayerController* PC = GWorld->GetFirstPlayerController())
	{
		PC->bShowMouseCursor = true;
		PC->DefaultMouseCursor = EMouseCursor::Crosshairs;
		// Game-only input mode so mouse clicks reach the player controller
		// (not swallowed by an invisible UI layer).
		FInputModeGameOnly GameOnly;
		GameOnly.SetConsumeCaptureMouseDown(false);
		PC->SetInputMode(GameOnly);

		UPlacementComponent* Placement = PC->FindComponentByClass<UPlacementComponent>();
		if (!Placement)
		{
			Placement = NewObject<UPlacementComponent>(PC, TEXT("Placement"));
			Placement->RegisterComponent();
		}

		UE_LOG(LogSimFramework, Log,
			TEXT("Player interaction enabled. Use 'sim.build <type>' to select a tool, then click the ground."));
		UE_LOG(LogSimFramework, Log,
			TEXT("Tool types: miner | minercopper | belt | factory | splitter | sink | connect | demolish | none"));
		UE_LOG(LogSimFramework, Log,
			TEXT("Connect mode = press-drag-release: hold LMB on the source building, drag the route (corners are recorded), release on the target building."));
		UE_LOG(LogSimFramework, Log,
			TEXT("Progression: sim.goals lists milestones & delivery progress; locked tools/recipes unlock via milestones."));
	}
}

void FSimConsole::Cmd_Build(const TArray<FString>& Args)
{
	if (!GWorld) return;
	APlayerController* PC = GWorld->GetFirstPlayerController();
	if (!PC) { UE_LOG(LogSimConsole, Warning, TEXT("no player controller")); return; }

	UPlacementComponent* Placement = PC->FindComponentByClass<UPlacementComponent>();
	if (!Placement)
	{
		UE_LOG(LogSimConsole, Warning, TEXT("no Placement component — run 'sim.play' first"));
		return;
	}
	USimRootSubsystem* Sim = GetSim();

	if (Args.Num() == 0)
	{
		UE_LOG(LogSimConsole, Log, TEXT("current tool: %s (mode %d)"),
			Placement->GetActiveTool().IsValid() ? *Placement->GetActiveTool().ToString() : TEXT("none"),
			static_cast<int32>(Placement->GetMode()));
		return;
	}

	const FString& A = Args[0].ToLower();
	if (A == TEXT("none"))            Placement->SelectNone();
	else if (A == TEXT("connect"))    Placement->SelectBeltTool();
	else if (A == TEXT("demolish"))   Placement->SelectDemolishTool();
	else if (A == TEXT("miner"))      Placement->SelectBuilding(FSimGameplayTags::Building_Miner());
	else if (A == TEXT("minercopper")) Placement->SelectBuilding(FSimGameplayTags::Building_MinerCopper());
	else if (A == TEXT("belt"))       Placement->SelectBuilding(FSimGameplayTags::Building_Belt());
	else if (A == TEXT("factory"))    Placement->SelectBuilding(FSimGameplayTags::Building_Factory());
	else if (A == TEXT("splitter"))   Placement->SelectBuilding(FSimGameplayTags::Building_Splitter());
	else if (A == TEXT("sink"))       Placement->SelectBuilding(FSimGameplayTags::Building_Sink());
	else
	{
		UE_LOG(LogSimConsole, Warning, TEXT("unknown tool: %s"), *A);
		return;
	}

	// Selection is allowed even when locked (so the preview still works), but
	// placing is refused in UPlacementComponent; warn here so the console
	// user understands why clicks do nothing.
	FGameplayTag SelectedTag = Placement->GetActiveTool();
	if (Placement->GetMode() == EPlacementMode::PlaceBuilding && SelectedTag.IsValid()
		&& Sim && Sim->GetProgression()
		&& !Sim->GetProgression()->IsBuildingUnlocked(SelectedTag))
	{
		UE_LOG(LogSimConsole, Warning, TEXT("Locked: %s is not unlocked yet (see sim.goals)"), *SelectedTag.ToString());
	}

	UE_LOG(LogSimConsole, Log, TEXT("tool = %s"), *A);
}

void FSimConsole::Cmd_Pause(const TArray<FString>& Args)
{
	if (USimRootSubsystem* Sim = GetSim()) Sim->SetPaused(true);
}

void FSimConsole::Cmd_Unpause(const TArray<FString>& Args)
{
	if (USimRootSubsystem* Sim = GetSim()) Sim->SetPaused(false);
}

void FSimConsole::Cmd_Step(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim) return;
	int32 N = 1;
	if (Args.Num() > 0) N = FCString::Atoi(*Args[0]);
	N = FMath::Clamp(N, 1, 10000);
	const bool bWasPaused = Sim->IsPaused();
	Sim->SetPaused(true);
	for (int32 i = 0; i < N; ++i) Sim->StepOnce();
	if (!bWasPaused) Sim->SetPaused(false);
	UE_LOG(LogSimConsole, Log, TEXT("stepped %d fixed ticks (sim-time now %.2fs)"), N, Sim->GetSimTime());
}

void FSimConsole::Cmd_Stats(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }

	const UBuildingSubsystem* B = Sim->GetBuildings();
	if (!B) return;

	UE_LOG(LogSimFramework, Log, TEXT("=== sim.stats @ t=%.2f speed=%.1f paused=%d buildings=%d ==="),
		Sim->GetSimTime(), Sim->GetSpeed(), Sim->IsPaused(), B->Count());

	for (const FBuildingInstance& Inst : B->GetAll())
	{
		FString Buf;
		for (const auto& KVP : Inst.Buffer)
		{
			Buf += FString::Printf(TEXT("[%s x%d] "), *KVP.Key.ToString(), KVP.Value);
		}

		const UBuildingDataAsset* Def = B->FindDefinition(Inst.Type);
		FString Extra;
		if (Def && Def->bIsSplitter)
		{
			const TCHAR* Mode =
				Inst.SplitterMode == ESplitterMode::Splitter ? TEXT("Split") : TEXT("Merge");
			const TCHAR* Strat =
				Inst.SplitterStrategy == ESplitterStrategy::RoundRobin ? TEXT("RR") :
				Inst.SplitterStrategy == ESplitterStrategy::Priority   ? TEXT("Prio") : TEXT("Filt");
			Extra = FString::Printf(TEXT(" [%s/%s next=%d]"), Mode, Strat, Inst.NextOutputIndex);
		}

		UE_LOG(LogSimFramework, Log,
			TEXT("  #%d %s pos=(%.0f,%.0f) recipe=%d craft=%d prog=%.2f buf=%s%s"),
			Inst.Id, *Inst.Type.ToString(), Inst.Position.X, Inst.Position.Y,
			Inst.RecipeId, Inst.bCrafting ? 1 : 0, Inst.Progress, *Buf, *Extra);
	}

	if (const ULogisticsSubsystem* L = Sim->GetLogistics())
	{
		UE_LOG(LogSimFramework, Log, TEXT("  --- belts (total items=%d) ---"), L->CountAllItems());
		for (const FLink& Link : L->GetLinks())
		{
			const FBeltState* Belt = L->FindBelt(Link.From, Link.To);
			if (!Belt) continue;

			// Compact histogram: which item types, and how spread along the belt.
			TMap<FGameplayTag, int32> TypeCounts;
			float MinDist = Belt->Length, MaxDist = 0.f;
			for (const FBeltItem& It : Belt->Items)
			{
				TypeCounts.FindOrAdd(It.Item)++;
				MinDist = FMath::Min(MinDist, It.Distance);
				MaxDist = FMath::Max(MaxDist, It.Distance);
			}
			FString Types;
			for (const auto& KVP : TypeCounts)
			{
				Types += FString::Printf(TEXT("%s x%d "), *KVP.Key.ToString(), KVP.Value);
			}
			const FString Spread = Belt->Items.Num() > 0
				? FString::Printf(TEXT("dist[%.0f..%.0f]/%.0f"), MinDist, MaxDist, Belt->Length)
				: TEXT("empty");
			UE_LOG(LogSimFramework, Log,
				TEXT("  belt %d->%d : %d items, %s, %s"),
				Link.From, Link.To, Belt->Items.Num(), *Spread, *Types);
		}
	}
}

void FSimConsole::Cmd_Save(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim || !Sim->GetBuildings()) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }

	int32 Slot = 0;
	if (Args.Num() > 0) Slot = FCString::Atoi(*Args[0]);

	USimSaveGame* SG = NewObject<USimSaveGame>();
	SG->SimTime = Sim->GetSimTime();
	SG->Speed   = Sim->GetSpeed();
	Sim->GetBuildings()->GatherSaveData(SG->Buildings, SG->Links);
	if (ULogisticsSubsystem* L = Sim->GetLogistics())
	{
		L->GatherBeltSaveData(SG->Belts);
	}
	if (UProgressionSubsystem* P = Sim->GetProgression())
	{
		SG->CompletedMilestones = P->GetCompletedMilestones().Array();
		SG->bUnlockedAll = P->IsUnlockAll();
	}

	const FString SlotName = FString::Printf(TEXT("BuildSim_%d"), Slot);
	const bool bOk = UGameplayStatics::SaveGameToSlot(SG, SlotName, 0);
	UE_LOG(LogSimFramework, Log, TEXT("save %s -> %s (%d buildings, %d links, %d belts)"),
		*SlotName, bOk ? TEXT("OK") : TEXT("FAIL"), SG->Buildings.Num(), SG->Links.Num(), SG->Belts.Num());
}

void FSimConsole::Cmd_Load(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim || !Sim->GetBuildings()) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }

	int32 Slot = 0;
	if (Args.Num() > 0) Slot = FCString::Atoi(*Args[0]);

	const FString SlotName = FString::Printf(TEXT("BuildSim_%d"), Slot);
	USaveGame* Raw = UGameplayStatics::LoadGameFromSlot(SlotName, 0);
	if (!Raw) { UE_LOG(LogSimConsole, Warning, TEXT("load %s -> not found"), *SlotName); return; }

	USimSaveGame* SG = Cast<USimSaveGame>(Raw);
	if (!SG) { UE_LOG(LogSimConsole, Warning, TEXT("load %s -> wrong type"), *SlotName); return; }

	Sim->GetBuildings()->LoadFromSaveData(SG->Buildings, SG->Links);
	if (ULogisticsSubsystem* L = Sim->GetLogistics())
	{
		L->LoadBeltSaveData(SG->Belts);
	}
	if (UProgressionSubsystem* P = Sim->GetProgression())
	{
		// Milestones must be registered before this restores (sim.test/sim.play
		// in this session, or the milestone list is empty and nothing re-unlocks).
		P->RestoreFromSave(SG->CompletedMilestones, SG->bUnlockedAll);
	}
	Sim->SetSpeed(SG->Speed);
	Sim->SetPaused(false);
	UE_LOG(LogSimFramework, Log, TEXT("load %s -> OK (%d buildings, %d links, %d belts, t=%.2f)"),
		*SlotName, SG->Buildings.Num(), SG->Links.Num(), SG->Belts.Num(), SG->SimTime);
}

void FSimConsole::Cmd_Validate(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }

	const UBuildingSubsystem* B = Sim->GetBuildings();
	const ULogisticsSubsystem* L = Sim->GetLogistics();
	if (!B || !L) return;

	UE_LOG(LogSimFramework, Log, TEXT("=== sim.validate @ t=%.2f buildings=%d links=%d ==="),
		Sim->GetSimTime(), B->Count(), L->GetLinks().Num());

	// Per-check accumulator: pass/fail counts + first failure detail.
	struct FCheck
	{
		int32 Pass = 0;
		int32 Fail = 0;
		FString FirstFail;
		void Record(bool bOk, const FString& Detail)
		{
			if (bOk) { ++Pass; }
			else     { if (Fail == 0) FirstFail = Detail; ++Fail; }
		}
	};
	auto LogCheck = [](const TCHAR* Name, const FCheck& C)
	{
		UE_LOG(LogSimFramework, Log, TEXT("  [%s] %-24s pass=%-6d fail=%-6d%s"),
			C.Fail == 0 ? TEXT("PASS") : TEXT("FAIL"), Name, C.Pass, C.Fail,
			C.Fail > 0 ? *FString::Printf(TEXT("  | first: %s"), *C.FirstFail) : TEXT(""));
	};

	constexpr float Tol = 0.01f;
	const float CS = USimRootSubsystem::GridCellSize;

	// Alignment helpers shared by the building checks.
	auto AlignedToGrid = [CS, Tol](float V)
	{
		const float Cells = V / CS;
		return FMath::Abs(Cells - FMath::RoundToFloat(Cells)) * CS <= Tol;
	};
	auto RotationQuantized = [Tol](float Rot)
	{
		const float Norm = FMath::Fmod(FMath::Abs(Rot), 360.f);
		return FMath::Abs(Norm - FMath::RoundToFloat(Norm / 90.f) * 90.f) <= Tol;
	};

	FCheck ItemOrder, ItemGap, ItemRange, GridAlign, RotStep, PathEnds, PathLen;

	//--- Belts: item ordering / spacing / range + path endpoints / length ---
	for (const FLink& Link : L->GetLinks())
	{
		const FBeltState* Belt = L->FindBelt(Link.From, Link.To);
		if (!Belt)
		{
			PathEnds.Record(false, FString::Printf(TEXT("belt %d->%d has no FBeltState"), Link.From, Link.To));
			continue;
		}

		for (int32 i = 0; i < Belt->Items.Num(); ++i)
		{
			const FBeltItem& It = Belt->Items[i];
			ItemRange.Record(It.Distance >= -Tol && It.Distance <= Belt->Length + Tol,
				FString::Printf(TEXT("belt %d->%d item[%d] dist=%.2f outside [0,%.2f]"),
					Link.From, Link.To, i, It.Distance, Belt->Length));

			if (i > 0)
			{
				const float Gap = Belt->Items[i - 1].Distance - It.Distance;
				ItemOrder.Record(Gap > 0.f,
					FString::Printf(TEXT("belt %d->%d items[%d,%d] not strictly descending (%.2f <= %.2f)"),
						Link.From, Link.To, i - 1, i, Belt->Items[i - 1].Distance, It.Distance));
				ItemGap.Record(Gap >= Belt->ItemSize - Tol,
					FString::Printf(TEXT("belt %d->%d items[%d,%d] gap=%.2f < ItemSize %.2f"),
						Link.From, Link.To, i - 1, i, Gap, Belt->ItemSize));
			}
		}

		if (Belt->Path.Num() >= 2)
		{
			const FVector2D WantStart = B->GetOutputPortWorld(Link.From);
			const FVector2D WantEnd   = B->GetInputPortWorld(Link.To);
			PathEnds.Record(
				FVector2D::Distance(Belt->Path[0], WantStart) <= Tol &&
				FVector2D::Distance(Belt->Path.Last(), WantEnd) <= Tol,
				FString::Printf(TEXT("belt %d->%d path[0]=(%.1f,%.1f) last=(%.1f,%.1f) != ports (%.1f,%.1f)/(%.1f,%.1f)"),
					Link.From, Link.To,
					Belt->Path[0].X, Belt->Path[0].Y, Belt->Path.Last().X, Belt->Path.Last().Y,
					WantStart.X, WantStart.Y, WantEnd.X, WantEnd.Y));

			float Arc = 0.f;
			for (int32 i = 1; i < Belt->Path.Num(); ++i)
			{
				Arc += FVector2D::Distance(Belt->Path[i - 1], Belt->Path[i]);
			}
			PathLen.Record(FMath::Abs(Arc - Belt->Length) <= Tol,
				FString::Printf(TEXT("belt %d->%d length=%.3f != path arc=%.3f"),
					Link.From, Link.To, Belt->Length, Arc));
		}
		else
		{
			PathEnds.Record(false, FString::Printf(TEXT("belt %d->%d path has %d points (<2)"),
				Link.From, Link.To, Belt->Path.Num()));
		}
	}

	//--- Buildings: grid alignment + quantized rotation ---
	for (const FBuildingInstance& Inst : B->GetAll())
	{
		GridAlign.Record(AlignedToGrid(Inst.Position.X) && AlignedToGrid(Inst.Position.Y),
			FString::Printf(TEXT("#%d %s pos=(%.2f,%.2f) off grid (cell=%.0f)"),
				Inst.Id, *Inst.Type.ToString(), Inst.Position.X, Inst.Position.Y, CS));
		RotStep.Record(RotationQuantized(Inst.Rotation),
			FString::Printf(TEXT("#%d %s rotation=%.2f not in {0,90,180,270}"),
				Inst.Id, *Inst.Type.ToString(), Inst.Rotation));
	}

	LogCheck(TEXT("item order"),        ItemOrder);
	LogCheck(TEXT("item spacing"),      ItemGap);
	LogCheck(TEXT("item dist range"),   ItemRange);
	LogCheck(TEXT("building on grid"),  GridAlign);
	LogCheck(TEXT("rotation quantized"), RotStep);
	LogCheck(TEXT("path endpoints"),    PathEnds);
	LogCheck(TEXT("path arc length"),   PathLen);

	const int32 TotalPass = ItemOrder.Pass + ItemGap.Pass + ItemRange.Pass
		+ GridAlign.Pass + RotStep.Pass + PathEnds.Pass + PathLen.Pass;
	const int32 TotalFail = ItemOrder.Fail + ItemGap.Fail + ItemRange.Fail
		+ GridAlign.Fail + RotStep.Fail + PathEnds.Fail + PathLen.Fail;
	if (TotalFail == 0)
	{
		UE_LOG(LogSimFramework, Log, TEXT("=== sim.validate: %d PASS, 0 FAIL — ALL CHECKS PASSED ==="), TotalPass);
	}
	else
	{
		UE_LOG(LogSimFramework, Warning, TEXT("=== sim.validate: %d PASS, %d FAIL — VALIDATION FAILED ==="), TotalPass, TotalFail);
	}
}

void FSimConsole::Cmd_Recipe(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim || !Sim->GetBuildings()) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }
	UBuildingSubsystem* B = Sim->GetBuildings();

	if (Args.Num() == 0)
	{
		UE_LOG(LogSimConsole, Warning, TEXT("usage: sim.recipe <id> [index]"));
		return;
	}

	const int32 Id = FCString::Atoi(*Args[0]);
	const FBuildingInstance* Inst = B->Find(Id);
	if (!Inst) { UE_LOG(LogSimConsole, Warning, TEXT("no building %d"), Id); return; }

	const UBuildingDataAsset* Def = B->FindDefinition(Inst->Type);
	if (!Def || Def->Recipes.Num() == 0)
	{
		UE_LOG(LogSimConsole, Warning, TEXT("building %d (%s) has no recipes"), Id, *Inst->Type.ToString());
		return;
	}

	// List mode: index + name + which one is active (locked recipes marked).
	if (Args.Num() == 1)
	{
		UProgressionSubsystem* P = Sim->GetProgression();
		UE_LOG(LogSimFramework, Log, TEXT("recipes of building %d (%s):"), Id, *Inst->Type.ToString());
		for (int32 i = 0; i < Def->Recipes.Num(); ++i)
		{
			const URecipeDataAsset* R = Def->Recipes[i].Get();
			const FString Name = R ? R->DisplayName.ToString() : TEXT("?");
			const bool bActive = (Inst->RecipeId == i);
			const bool bLocked = P && R && !P->IsRecipeUnlocked(R->RecipeTag);
			UE_LOG(LogSimFramework, Log, TEXT("  [%d] %s%s%s"), i, *Name,
				bActive ? TEXT("  <- current") : TEXT(""),
				bLocked ? TEXT("  (locked)") : TEXT(""));
		}
		return;
	}

	// Set mode.
	const int32 Index = FCString::Atoi(*Args[1]);
	if (Index < 0 || Index >= Def->Recipes.Num())
	{
		UE_LOG(LogSimConsole, Warning, TEXT("set recipe %d failed (index out of range 0..%d?)"), Index, Def->Recipes.Num() - 1);
		return;
	}

	// Progression gate (interaction-layer only; SetRecipe itself stays permissive).
	if (const URecipeDataAsset* Want = Def->Recipes[Index].Get())
	{
		if (Sim->GetProgression() && !Sim->GetProgression()->IsRecipeUnlocked(Want->RecipeTag))
		{
			UE_LOG(LogSimConsole, Warning, TEXT("Locked: recipe %s is not unlocked yet (see sim.goals)"), *Want->RecipeTag.ToString());
			return;
		}
	}

	if (!B->SetRecipe(Id, Index))
	{
		UE_LOG(LogSimConsole, Warning, TEXT("set recipe %d failed"), Index);
		return;
	}
	const URecipeDataAsset* R = Def->Recipes[Index].Get();
	UE_LOG(LogSimFramework, Log, TEXT("building %d recipe -> [%d] %s"), Id, Index,
		R ? *R->DisplayName.ToString() : TEXT("?"));
}

void FSimConsole::Cmd_Goals(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }
	UProgressionSubsystem* P = Sim->GetProgression();
	if (!P) return;

	TArray<FMilestoneGoalStatus> Goals;
	P->QueryGoals(Goals);

	if (Goals.Num() == 0)
	{
		UE_LOG(LogSimFramework, Log, TEXT("no milestones registered (run sim.test/sim.play first)"));
		return;
	}

	// Tag string "Item.Ingot.Iron" -> "Iron" for compact progress lines.
	auto ShortName = [](const FGameplayTag& Tag) -> FString
	{
		FString S = Tag.ToString();
		int32 Pos = INDEX_NONE;
		if (S.FindLastChar(TEXT('.'), Pos) && Pos + 1 < S.Len()) S = S.RightChop(Pos + 1);
		return S;
	};

	UE_LOG(LogSimFramework, Log, TEXT("=== sim.goals (unlockAll=%d) ==="), P->IsUnlockAll() ? 1 : 0);
	int32 DoneCount = 0;
	for (const FMilestoneGoalStatus& G : Goals)
	{
		FString Progress;
		for (int32 i = 0; i < G.Requirements.Num(); ++i)
		{
			Progress += FString::Printf(TEXT("%s x%d/%d "),
				*ShortName(G.Requirements[i].Item), G.Delivered[i], G.Requirements[i].Count);
		}
		UE_LOG(LogSimFramework, Log, TEXT("  [%s] %s: %s"),
			G.bCompleted ? TEXT("DONE") : TEXT("...."),
			*(G.DisplayName.IsEmpty() ? G.Tag.ToString() : G.DisplayName.ToString()),
			*Progress.TrimEnd());
		if (G.bCompleted) ++DoneCount;
	}

	if (DoneCount == Goals.Num())
	{
		UE_LOG(LogSimFramework, Log, TEXT("All %d milestones complete — VICTORY"), Goals.Num());
	}
}

void FSimConsole::Cmd_UnlockAll(const TArray<FString>& Args)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return; }
	if (UProgressionSubsystem* P = Sim->GetProgression())
	{
		P->UnlockAll();
		UE_LOG(LogSimFramework, Log, TEXT("all buildings and recipes unlocked"));
	}
}
