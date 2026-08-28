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
#include "Sim/UCurrencySubsystem.h"
#include "Sim/UOreFieldSubsystem.h"
#include "Sim/UEconomySubsystem.h"
#include "Actor/ASimTestRig.h"
#include "Actor/ABeltRenderer.h"
#include "Actor/ABuildingRenderer.h"
#include "Actor/AOreRenderer.h"
#include "Interaction/UPlacementComponent.h"
#include "Interaction/ABuildSimPlayerController.h"
#include "Interaction/ABuildSimPawn.h"

#include "Engine/World.h"
#include "Engine/GameInstance.h"
#include "Engine/DirectionalLight.h"
#include "Engine/SkyLight.h"
#include "Components/SkyLightComponent.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "Camera/CameraComponent.h"
#include "Components/InstancedStaticMeshComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SceneCaptureComponent2D.h"
#include "Engine/StaticMesh.h"
#include "Engine/TextureRenderTarget2D.h"
#include "ImageUtils.h"
#include "ShaderCompiler.h"
#include "StaticMeshCompiler.h"
#include "Misc/Paths.h"
#include "HAL/FileManager.h"
#include "HAL/IConsoleManager.h"
#include "HAL/PlatformFileManager.h"
#include "Containers/Ticker.h"
#include "HAL/PlatformMisc.h"
#include "HAL/PlatformProcess.h"

DEFINE_LOG_CATEGORY_STATIC(LogSimConsole, Log, All);
DEFINE_LOG_CATEGORY_STATIC(LogSimFramework, Log, All);  // category for sim.* user-facing logs
DEFINE_LOG_CATEGORY_STATIC(LogSimSmoke, Log, All);      // category for sim.smoke fingerprints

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

//==========================================================================
// sim.smoke support
//==========================================================================

/** Ticks the deferred smoke launcher waits for world readiness before
 *  giving up (~30s at 60fps). */
static constexpr int32 SmokeReadyTimeoutTicks = 1800;

/** Shared state between Cmd_Smoke and its deferred ticker. */
struct FSmokeState
{
	int32 Steps = 6000;
	bool  bQuit = false;
	bool  bShot = false;
	int32 WaitTicks = 0;
};

/** Accumulates [SMOKE] step results and prints one line per step. */
struct FSmokeResults
{
	int32 Total = 0;
	int32 Failed = 0;
	void Record(const TCHAR* Name, bool bOk, const FString& Detail)
	{
		++Total;
		if (!bOk) ++Failed;
		UE_LOG(LogSimSmoke, Log, TEXT("[SMOKE] %s: %s (%s)"),
			Name, bOk ? TEXT("PASS") : TEXT("FAIL"), *Detail);
	}
};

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
	AddCmd(TEXT("sim.undo"),    TEXT("Undo the last demolish (single or marquee; same as Z in demolish mode)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Undo));
	AddCmd(TEXT("sim.smoke"),   TEXT("Run the scripted smoke test: build chain, step, validate, save/load, demolish+undo. Args: [steps=6000] [quit] [shot]"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Smoke));
	AddCmd(TEXT("sim.money"),   TEXT("Print the current money balance"),                           FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Money));
	AddCmd(TEXT("sim.setmoney"), TEXT("sim.setmoney <n>  set the money balance (cheat)"),          FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_SetMoney));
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

		// Same for the ore patches (built once from the static field).
		bool bHasOreRenderer = false;
		for (TActorIterator<AActor> It(GWorld, AOreRenderer::StaticClass()); It; ++It) { bHasOreRenderer = true; break; }
		if (!bHasOreRenderer)
		{
			FActorSpawnParameters P;
			P.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
			GWorld->SpawnActor<AOreRenderer>(AOreRenderer::StaticClass(), FVector::ZeroVector, FRotator::ZeroRotator, P);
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
	EnsureRenderer(AOreRenderer::StaticClass());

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
			Buf += FString::Printf(TEXT("[%s x%d] "), *USimContentRegistry::GetItemDisplayName(KVP.Key), KVP.Value);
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

		// Rate + bottleneck suffix (absent for belts / never-ticked buildings).
		FString RateExtra;
		if (const UEconomySubsystem* Economy = Sim->GetEconomy())
		{
			float OutPerMin = 0.f, InPerMin = 0.f;
			if (Economy->GetBuildingRates(Inst.Id, OutPerMin, InPerMin))
			{
				RateExtra = FString::Printf(TEXT(" out=%.1f/min in=%.1f/min state=%s"),
					OutPerMin, InPerMin,
					UEconomySubsystem::WorkStateToText(Economy->GetBuildingWorkState(Inst.Id)));
			}
		}

		UE_LOG(LogSimFramework, Log,
			TEXT("  #%d %s pos=(%.0f,%.0f) recipe=%d craft=%d prog=%.2f buf=%s%s%s"),
			Inst.Id, *Inst.Type.ToString(), Inst.Position.X, Inst.Position.Y,
			Inst.RecipeId, Inst.bCrafting ? 1 : 0, Inst.Progress, *Buf, *Extra, *RateExtra);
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
	if (UCurrencySubsystem* C = Sim->GetCurrency())
	{
		SG->CurrencyBalance = C->GetBalance();
	}

	const FString SlotName = FString::Printf(TEXT("BuildSim_%d"), Slot);
	const bool bOk = UGameplayStatics::SaveGameToSlot(SG, SlotName, 0);
	UE_LOG(LogSimFramework, Log, TEXT("save %s -> %s (%d buildings, %d links, %d belts)"),
		*SlotName, bOk ? TEXT("OK") : TEXT("FAIL"), SG->Buildings.Num(), SG->Links.Num(), SG->Belts.Num());
}

/**
 * Load body shared by sim.load and sim.smoke; returns true only when the slot
 * was found, had the right type, and was applied to the sim.
 */
static bool LoadSlotCore(int32 Slot)
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim || !Sim->GetBuildings()) { UE_LOG(LogSimConsole, Warning, TEXT("no sim")); return false; }

	const FString SlotName = FString::Printf(TEXT("BuildSim_%d"), Slot);
	USaveGame* Raw = UGameplayStatics::LoadGameFromSlot(SlotName, 0);
	if (!Raw) { UE_LOG(LogSimConsole, Warning, TEXT("load %s -> not found"), *SlotName); return false; }

	USimSaveGame* SG = Cast<USimSaveGame>(Raw);
	if (!SG) { UE_LOG(LogSimConsole, Warning, TEXT("load %s -> wrong type"), *SlotName); return false; }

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
	if (UCurrencySubsystem* C = Sim->GetCurrency())
	{
		// Legacy saves predate the wallet: seed the starting balance and note
		// it in the log; otherwise restore verbatim. The sink snapshot resets
		// either way so freshly loaded buffers never double-pay.
		if (SG->CurrencyBalance <= 0)
		{
			C->SetBalance(UCurrencySubsystem::StartingMoney);
			UE_LOG(LogSimFramework, Log, TEXT("save has no currency — seeding starting balance %d"),
				UCurrencySubsystem::StartingMoney);
		}
		else
		{
			C->SetBalance(SG->CurrencyBalance);
		}
		C->ResetSinkSnapshot();
	}
	Sim->SetSpeed(SG->Speed);
	Sim->SetPaused(false);
	UE_LOG(LogSimFramework, Log, TEXT("load %s -> OK (%d buildings, %d links, %d belts, t=%.2f)"),
		*SlotName, SG->Buildings.Num(), SG->Links.Num(), SG->Belts.Num(), SG->SimTime);
	return true;
}

void FSimConsole::Cmd_Load(const TArray<FString>& Args)
{
	int32 Slot = 0;
	if (Args.Num() > 0) Slot = FCString::Atoi(*Args[0]);
	LoadSlotCore(Slot);
}

/**
 * Validation body shared by sim.validate and sim.smoke: runs every invariant
 * check, logs each check's pass/fail line, and returns the total fail count.
 */
static int32 RunValidationCore()
{
	USimRootSubsystem* Sim = GetSim();
	if (!Sim || !Sim->GetBuildings() || !Sim->GetLogistics())
	{
		UE_LOG(LogSimConsole, Warning, TEXT("validate: no sim"));
		return 1;
	}

	const UBuildingSubsystem* B = Sim->GetBuildings();
	const ULogisticsSubsystem* L = Sim->GetLogistics();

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

	return ItemOrder.Fail + ItemGap.Fail + ItemRange.Fail
		+ GridAlign.Fail + RotStep.Fail + PathEnds.Fail + PathLen.Fail;
}

void FSimConsole::Cmd_Validate(const TArray<FString>& Args)
{
	const int32 TotalFail = RunValidationCore();
	if (TotalFail == 0)
	{
		UE_LOG(LogSimFramework, Log, TEXT("=== sim.validate: ALL CHECKS PASSED ==="));
	}
	else
	{
		UE_LOG(LogSimFramework, Warning, TEXT("=== sim.validate: %d FAIL — VALIDATION FAILED ==="), TotalFail);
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

	// Chinese item names for compact progress lines (registry lookup with
	// tag-leaf fallback for unknown tags).
	auto ShortName = [](const FGameplayTag& Tag) -> FString
	{
		return USimContentRegistry::GetItemDisplayName(Tag);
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

void FSimConsole::Cmd_Undo(const TArray<FString>& Args)
{
	if (!GWorld) { UE_LOG(LogSimConsole, Warning, TEXT("no world")); return; }

	// Same PC lookup pattern as Cmd_Play; the placement component owns the
	// demolish undo stack.
	ABuildSimPlayerController* PC = Cast<ABuildSimPlayerController>(GWorld->GetFirstPlayerController());
	UPlacementComponent* Placement = PC ? PC->GetPlacement() : nullptr;
	if (!Placement)
	{
		UE_LOG(LogSimConsole, Warning, TEXT("sim.undo: no placement component — run 'sim.play' first"));
		return;
	}
	Placement->UndoLastDemolish();
}

void FSimConsole::Cmd_Money(const TArray<FString>& Args)
{
	if (USimRootSubsystem* Sim = GetSim())
	{
		if (UCurrencySubsystem* C = Sim->GetCurrency())
		{
			UE_LOG(LogSimFramework, Log, TEXT("balance = %d"), C->GetBalance());
		}
	}
}

void FSimConsole::Cmd_SetMoney(const TArray<FString>& Args)
{
	if (USimRootSubsystem* Sim = GetSim())
	{
		if (UCurrencySubsystem* C = Sim->GetCurrency())
		{
			const int32 N = Args.Num() > 0 ? FCString::Atoi(*Args[0]) : 0;
			C->SetBalance(N);
			UE_LOG(LogSimFramework, Log, TEXT("balance set to %d"), N);
		}
	}
}

void FSimConsole::Cmd_Smoke(const TArray<FString>& Args)
{
	// Parse "[steps] [quit] [shot]": any argument spelled "quit"/"shot" arms
	// its flag; a positive first numeric argument overrides the step count.
	TSharedPtr<FSmokeState> Ctx = MakeShared<FSmokeState>();
	for (const FString& A : Args)
	{
		if      (A.ToLower() == TEXT("quit")) Ctx->bQuit = true;
		else if (A.ToLower() == TEXT("shot")) Ctx->bShot = true;
	}
	if (Args.Num() > 0)
	{
		const int32 Parsed = FCString::Atoi(*Args[0]);
		if (Parsed > 0) Ctx->Steps = Parsed;  // "quit"/"shot" parse to 0 and are ignored here
	}
	Ctx->Steps = FMath::Clamp(Ctx->Steps, 1, 10000);

	// ExecCmds can fire during engine init, long before a world exists, so
	// defer via the core ticker: wait for world + sim + player controller,
	// then run the whole sequence synchronously in one tick.
	UE_LOG(LogSimSmoke, Log, TEXT("sim.smoke queued: steps=%d quit=%d shot=%d — waiting for world..."),
		Ctx->Steps, Ctx->bQuit ? 1 : 0, Ctx->bShot ? 1 : 0);
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda(
		[Ctx](float)
		{
			++Ctx->WaitTicks;
			if (!(GWorld && GetSim() && GWorld->GetFirstPlayerController()))
			{
				if (Ctx->WaitTicks < SmokeReadyTimeoutTicks)
				{
					return true;  // not ready yet, keep waiting
				}
				UE_LOG(LogSimSmoke, Warning,
					TEXT("=== SMOKE: FAIL (world never became ready after %d ticks) ==="), Ctx->WaitTicks);
				if (Ctx->bQuit)
				{
					FPlatformMisc::RequestExitWithStatus(true, 7);
				}
				return false;
			}
			RunSmokeSequence(Ctx->Steps, Ctx->bQuit, Ctx->bShot);
			return false;  // one-shot: stop the ticker
		}));
}

/**
 * Frames every building with the spectator pawn's ortho camera, then grabs
 * that framing through a temporary USceneCaptureComponent2D and writes it to
 * Saved/Screenshots/SmokeShot.png. The console screenshot commands (HighResShot
 * / shot) silently never land in this project's -game mode — their capture
 * rides on the Slate viewport present tick — so this path bypasses them
 * entirely: the SceneCapture renders on its own and the PNG is written
 * synchronously from the render-target readback. The capture completes on a
 * later render frame, so a short one-shot ticker waits ~3 ticks before
 * reading, saving, destroying the helper actor, and (when bQuit) exiting with
 * the smoke verdict. Returns true when that deferred work (including the
 * exit) was scheduled, so the caller must skip its own immediate exit.
 */
static bool CaptureSmokeShot(bool bAllPassed, bool bQuit)
{
	ABuildSimPawn* Pawn = nullptr;
	for (TActorIterator<ABuildSimPawn> It(GWorld); It; ++It) { Pawn = *It; break; }

	USimRootSubsystem* Sim = GetSim();
	UBuildingSubsystem* B = Sim ? Sim->GetBuildings() : nullptr;
	if (!Pawn || !B || B->Count() == 0)
	{
		UE_LOG(LogSimSmoke, Warning, TEXT("[SMOKE] shot: FAIL (pawn found=%d, buildings=%d)"),
			Pawn ? 1 : 0, B ? B->Count() : 0);
		return false;  // no shot; let the caller's normal exit path run
	}

	// Frame the union of all building positions: pawn at the bounds center,
	// smallest power-of-two ortho width that fits the largest span * 1.2.
	FVector2D Min(TNumericLimits<float>::Max(), TNumericLimits<float>::Max());
	FVector2D Max(TNumericLimits<float>::Lowest(), TNumericLimits<float>::Lowest());
	for (const FBuildingInstance& Inst : B->GetAll())
	{
		Min = FVector2D::Min(Min, Inst.Position);
		Max = FVector2D::Max(Max, Inst.Position);
	}
	const FVector Center((Min.X + Max.X) * 0.5f, (Min.Y + Max.Y) * 0.5f, 0.f);
	const float Span = FMath::Max(Max.X - Min.X, Max.Y - Min.Y) * 1.2f;

	float OrthoWidth = 512.f;
	while (OrthoWidth < Span && OrthoWidth < 8192.f)
	{
		OrthoWidth *= 2.f;  // stay on the 512<<level ladder
	}

	Pawn->SetActorLocation(Center);
	UCameraComponent* Cam = Pawn->GetCamera();
	if (Cam)
	{
		Cam->SetOrthoWidth(OrthoWidth);
	}
	UE_LOG(LogSimSmoke, Log, TEXT("[SMOKE] shot: pawn found, ortho width used=%.0f"), OrthoWidth);

	// Temporary capture rig: a bare actor whose root is the capture component,
	// mirroring the pawn camera's world transform (same -55deg pitch) and
	// ortho width, rendering into a private 1280x720 LDR target.
	FActorSpawnParameters SP;
	SP.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	AActor* ShotActor = GWorld->SpawnActor<AActor>(AActor::StaticClass(), Center, FRotator::ZeroRotator, SP);
	if (!ShotActor || !Cam)
	{
		UE_LOG(LogSimSmoke, Warning, TEXT("[SMOKE] shot: FAIL (actor spawned=%d, camera=%d)"),
			ShotActor ? 1 : 0, Cam ? 1 : 0);
		return false;
	}

	USceneCaptureComponent2D* Cap = NewObject<USceneCaptureComponent2D>(ShotActor, TEXT("SmokeSceneCapture"));
	ShotActor->SetRootComponent(Cap);
	Cap->RegisterComponent();
	Cap->SetWorldTransform(Cam->GetComponentTransform());

	// Lighting: the empty headless world has no sun/sky at all, and every
	// building uses a LIT material (black without light). Bring our own —
	// but only when the world doesn't already carry one: on the formal map
	// (SimMain) the level has its own DirectionalLight/SkyLight, and a second
	// sun would mean twin shadows. Attach spawned lights to the rig actor
	// (root already set above) so one Destroy() cleans them up; map-owned
	// lights stay in the level, and the shot's lighting then matches PIE.
	bool bHasSun = false;
	for (TActorIterator<ADirectionalLight> SunIt(GWorld); SunIt; ++SunIt) { bHasSun = true; break; }
	bool bHasSky = false;
	for (TActorIterator<ASkyLight> SkyIt(GWorld); SkyIt; ++SkyIt) { bHasSky = true; break; }

	ADirectionalLight* Sun = nullptr;
	if (!bHasSun)
	{
		Sun = GWorld->SpawnActor<ADirectionalLight>(ADirectionalLight::StaticClass(),
			Center + FVector(0.f, 0.f, 4096.f), FRotator(-50.f, -35.f, 0.f), SP);
	}
	ASkyLight* Sky = nullptr;
	if (!bHasSky)
	{
		Sky = GWorld->SpawnActor<ASkyLight>(ASkyLight::StaticClass(), Center, FRotator::ZeroRotator, SP);
	}
	if (Sun)
	{
		Sun->AttachToActor(ShotActor, FAttachmentTransformRules::KeepWorldTransform);
	}
	if (Sky)
	{
		Sky->AttachToActor(ShotActor, FAttachmentTransformRules::KeepWorldTransform);
		if (USkyLightComponent* SkyComp = Cast<USkyLightComponent>(Sky->GetLightComponent()))
		{
			SkyComp->RecaptureSky();
		}
	}
	UE_LOG(LogSimSmoke, Log, TEXT("[SMOKE] shot: lighting from %s"),
		(bHasSun || bHasSky) ? TEXT("map") : TEXT("spawned rig lights"));

	UTextureRenderTarget2D* RT = NewObject<UTextureRenderTarget2D>();
	RT->InitCustomFormat(1280, 720, PF_B8G8R8A8, /*bInForceLinearGamma=*/true);

	Cap->ProjectionType = ECameraProjectionMode::Orthographic;
	Cap->OrthoWidth = OrthoWidth;
	Cap->bCaptureEveryFrame = false;
	Cap->bCaptureOnMovement = false;
	Cap->CaptureSource = ESceneCaptureSource::SCS_FinalColorLDR;
	// Deterministic exposure: no eye-adaptation drift between runs.
	Cap->PostProcessSettings.bOverride_AutoExposureMethod = true;
	Cap->PostProcessSettings.AutoExposureMethod = EAutoExposureMethod::AEM_Manual;
	Cap->PostProcessSettings.bOverride_AutoExposureBias = true;
	Cap->PostProcessSettings.AutoExposureBias = 0.f;
	// Same pixelate blendable chain the pawn camera carries, so the PNG gets
	// the post-processing a player would actually see.
	Cap->PostProcessSettings.WeightedBlendables = Cam->PostProcessSettings.WeightedBlendables;
	Cap->TextureTarget = RT;

	// Readiness gating, learned the hard way: MIC shaders and engine meshes
	// compile/stream ASYNC, and their jobs only appear in the managers AFTER a
	// render has requested them. Polling "jobs == 0" before any render is a
	// false pass — the shot then catches stand-in grey materials with zero
	// warnings. So: 1) fire a throwaway warm capture immediately (its render
	// enqueues every needed shader/mesh job), 2) wait a few ticks for the jobs
	// to show up, 3) drain until both managers are idle, 4) real capture,
	// settle, read back, save.
	const FString SavePath = FPaths::Combine(FPaths::ProjectSavedDir(), TEXT("Screenshots"), TEXT("SmokeShot.png"));
	TWeakObjectPtr<UTextureRenderTarget2D> WeakRT(RT);
	TWeakObjectPtr<AActor> WeakActor(ShotActor);
	TWeakObjectPtr<USceneCaptureComponent2D> WeakCap(Cap);
	Cap->CaptureScene();  // warm: enqueue shader/mesh jobs; content discarded
	struct FShotWait { int32 Phase = 0; int32 N = 3; int32 GuardTicks = 1800; };
	TSharedPtr<FShotWait> Wait = MakeShared<FShotWait>();
	FTSTicker::GetCoreTicker().AddTicker(FTickerDelegate::CreateLambda(
		[WeakRT, WeakActor, WeakCap, Wait, SavePath, bAllPassed, bQuit](float)
		{
			const bool bShadersDone = !GShaderCompilingManager
				|| GShaderCompilingManager->GetNumRemainingJobs() == 0;
			const bool bMeshesDone = FStaticMeshCompilingManager::Get().GetNumRemainingMeshes() == 0;

			switch (Wait->Phase)
			{
			case 0:  // let the warm capture render and enqueue its jobs
				if (--Wait->N > 0) return true;
				Wait->Phase = 1;
				return true;

			case 1:  // drain all async compile/stream jobs, then real capture
				if (!(bShadersDone && bMeshesDone))
				{
					if (--Wait->GuardTicks > 0) return true;
					UE_LOG(LogSimSmoke, Warning,
						TEXT("[SMOKE] shot: readiness wait timed out (shaders=%d meshes=%d) — capturing anyway"),
						GShaderCompilingManager ? GShaderCompilingManager->GetNumRemainingJobs() : -1,
						FStaticMeshCompilingManager::Get().GetNumRemainingMeshes());
				}
				if (USceneCaptureComponent2D* LiveCap = WeakCap.Get())
				{
					LiveCap->CaptureScene();  // the real one
				}
				Wait->Phase = 2;
				Wait->N = 3;  // settle: let the capture land in the RT
				return true;

			default:
				break;
			}

			if (--Wait->N > 0)
			{
				return true;
			}

			auto SavePng = [&](const FString& Path) -> bool
			{
				if (UTextureRenderTarget2D* LiveRT = WeakRT.Get())
				{
					FImage Image;
					if (FImageUtils::GetRenderTargetImage(LiveRT, Image))
					{
						IPlatformFile& PF = FPlatformFileManager::Get().GetPlatformFile();
						PF.CreateDirectoryTree(*FPaths::GetPath(Path));
						return FImageUtils::SaveImageByExtension(*Path, Image);
					}
				}
				return false;
			};

			const bool bSaved = SavePng(SavePath);
			if (bSaved)
			{
				UE_LOG(LogSimSmoke, Log, TEXT("[SMOKE] shot: saved %s"), *SavePath);
			}
			else
			{
				UE_LOG(LogSimSmoke, Warning,
					TEXT("[SMOKE] shot: FAIL (render-target readback or PNG save failed) — %s"), *SavePath);
			}

			if (AActor* Helper = WeakActor.Get())
			{
				Helper->Destroy();
			}

			// The disk write is done, so the exit can follow immediately.
			if (bQuit)
			{
				if (bAllPassed) FPlatformMisc::RequestExit(false);
				else            FPlatformMisc::RequestExitWithStatus(true, 7);
			}
			return false;
		}));
	return bQuit;
}

void FSimConsole::RunSmokeSequence(int32 Steps, bool bQuit, bool bShot)
{
	FSmokeResults R;
	UE_LOG(LogSimSmoke, Log, TEXT("=== SMOKE: start (steps=%d quit=%d shot=%d) ==="),
		Steps, bQuit ? 1 : 0, bShot ? 1 : 0);

	//--- 1. setup: interaction surface + the full-chain test rig ---
	Cmd_Play(TArray<FString>());
	EnsureTestRigAndRenderer(4);

	USimRootSubsystem* Sim = GetSim();
	UBuildingSubsystem* B = Sim ? Sim->GetBuildings() : nullptr;
	ULogisticsSubsystem* L = Sim ? Sim->GetLogistics() : nullptr;
	const bool bSetupOk = B && L && B->Count() > 0 && L->GetLinks().Num() > 0;
	R.Record(TEXT("setup"), bSetupOk,
		FString::Printf(TEXT("buildings=%d links=%d"), B ? B->Count() : 0, L ? L->GetLinks().Num() : 0));

	//--- 2. corner belt: rebuild the first link with one off-axis waypoint ---
	float CornerLength = -1.f;
	{
		bool bOk = false;
		FString Detail = TEXT("setup failed");
		if (bSetupOk)
		{
			const FLink First = L->GetLinks()[0];
			const FVector2D Wp = (B->GetOutputPortWorld(First.From) + B->GetInputPortWorld(First.To)) * 0.5f
				+ FVector2D(0.f, 128.f);
			L->Disconnect(First.From, First.To);
			const bool bConnected = L->Connect(First.From, First.To, { Wp });
			const FBeltState* Belt = L->FindBelt(First.From, First.To);
			const int32 PathPoints = Belt ? Belt->Path.Num() : 0;
			CornerLength = Belt ? Belt->Length : -1.f;
			bOk = bConnected && PathPoints == 3 && CornerLength > 0.f;
			Detail = FString::Printf(TEXT("path points=%d length=%.1f"), PathPoints, CornerLength);
		}
		R.Record(TEXT("corner belt"), bOk, Detail);
	}

	//--- 3. production: fixed steps, then the sink must hold items ---
	{
		bool bOk = false;
		int32 SinkItems = -1;
		if (bSetupOk)
		{
			// Same pause protection pattern as Cmd_Step: freeze the realtime
			// scheduler while we advance deterministically.
			const bool bWasPaused = Sim->IsPaused();
			Sim->SetPaused(true);
			for (int32 i = 0; i < Steps; ++i) Sim->StepOnce();
			if (!bWasPaused) Sim->SetPaused(false);

			SinkItems = 0;
			for (const FBuildingInstance& Inst : B->GetAll())
			{
				if (Inst.Type != FSimGameplayTags::Building_Sink()) continue;
				for (const TPair<FGameplayTag, int32>& KVP : Inst.Buffer) SinkItems += KVP.Value;
			}
			bOk = SinkItems > 0;
		}
		R.Record(TEXT("production"), bOk,
			FString::Printf(TEXT("sink buffer items=%d after %d ticks"), SinkItems, bSetupOk ? Steps : 0));
	}

	//--- 4. rates: miners produce, factories produce AND consume ---
	{
		UEconomySubsystem* Economy = Sim ? Sim->GetEconomy() : nullptr;
		float MinerOut = -1.f, FactoryOut = -1.f, FactoryIn = -1.f;
		if (Economy && bSetupOk)
		{
			for (const FBuildingInstance& Inst : B->GetAll())
			{
				float OutPerMin = 0.f, InPerMin = 0.f;
				if (!Economy->GetBuildingRates(Inst.Id, OutPerMin, InPerMin)) continue;
				if (Inst.Type == FSimGameplayTags::Building_Miner())
				{
					MinerOut = FMath::Max(MinerOut, OutPerMin);
				}
				else if (Inst.Type == FSimGameplayTags::Building_Factory()
					&& OutPerMin > 0.f && InPerMin > 0.f)
				{
					FactoryOut = FMath::Max(FactoryOut, OutPerMin);
					FactoryIn  = FMath::Max(FactoryIn, InPerMin);
				}
			}
		}
		const bool bOk = MinerOut > 0.f && FactoryOut > 0.f && FactoryIn > 0.f;
		R.Record(TEXT("rates"), bOk,
			FString::Printf(TEXT("miner out=%.1f/min, factory out=%.1f/min in=%.1f/min"),
				MinerOut, FactoryOut, FactoryIn));
	}

	//--- 5. ore field: deterministic layout spot checks ---
	{
		UOreFieldSubsystem* Ore = Sim ? Sim->GetOreField() : nullptr;
		const EOreType IronCell   = Ore ? Ore->GetOreAt(FIntPoint(0, 0))  : EOreType::None;
		const EOreType CopperCell = Ore ? Ore->GetOreAt(FIntPoint(0, 2))  : EOreType::None;
		const EOreType EmptyCell  = Ore ? Ore->GetOreAt(FIntPoint(50, 50)) : EOreType::None;
		const bool bOk = Ore
			&& IronCell == EOreType::Iron
			&& CopperCell == EOreType::Copper
			&& EmptyCell == EOreType::None;
		R.Record(TEXT("ore field"), bOk,
			FString::Printf(TEXT("(0,0)=%d (0,2)=%d (50,50)=%d"),
				static_cast<int32>(IronCell), static_cast<int32>(CopperCell), static_cast<int32>(EmptyCell)));
	}

	//--- 6. currency: sinks accrued while production stepped (the rig bypasses
	//    placement costs, so the balance can only have grown) ---
	{
		UCurrencySubsystem* C = Sim ? Sim->GetCurrency() : nullptr;
		const int32 Balance = C ? C->GetBalance() : UCurrencySubsystem::StartingMoney;
		const bool bOk = Balance > UCurrencySubsystem::StartingMoney;
		R.Record(TEXT("currency"), bOk,
			FString::Printf(TEXT("balance=%d (start %d)"), Balance, UCurrencySubsystem::StartingMoney));
	}

	//--- 7. validate: invariant checks must be clean ---
	const int32 ValidateFails1 = RunValidationCore();
	R.Record(TEXT("validate"), ValidateFails1 == 0,
		FString::Printf(TEXT("%d check fail(s)"), ValidateFails1));

	//--- 8. save/load: counts + the corner belt survive a round trip ---
	{
		bool bOk = false;
		FString Detail = TEXT("setup failed");
		if (bSetupOk)
		{
			// Delete first: a stale slot from a previous run holds identical
			// counts (deterministic scenario) and would false-PASS if the fresh
			// save or the load silently failed.
			const FString SlotName = TEXT("BuildSim_99");
			UGameplayStatics::DeleteGameInSlot(SlotName, 0);

			TArray<FString> SlotArgs = { TEXT("99") };
			Cmd_Save(SlotArgs);

			// SaveGameToSlot hands the disk write to a worker thread and returns
			// before the file exists; poll for it (up to ~1s) before loading.
			bool bSaveLanded = false;
			for (int32 i = 0; i < 200 && !bSaveLanded; ++i)
			{
				FPlatformProcess::Sleep(0.005f);
				bSaveLanded = UGameplayStatics::DoesSaveGameExist(SlotName, 0);
			}

			const int32 SavedBuildingCount = B->Count();
			const int32 SavedLinkCount = L->GetLinks().Num();
			const bool bLoaded = bSaveLanded && LoadSlotCore(99);

			// Building ids survive load (id = array index), and the corner
			// belt is the only 3-point path in the chain — find it by shape.
			int32 CornerBelts = 0;
			float LoadedCornerLength = -1.f;
			for (const FLink& Link : L->GetLinks())
			{
				const FBeltState* Belt = L->FindBelt(Link.From, Link.To);
				if (Belt && Belt->Path.Num() == 3)
				{
					++CornerBelts;
					LoadedCornerLength = Belt->Length;
				}
			}
			const int32 ValidateFails2 = RunValidationCore();
			bOk = bLoaded
				&& B->Count() == SavedBuildingCount
				&& L->GetLinks().Num() == SavedLinkCount
				&& CornerBelts == 1
				&& FMath::Abs(LoadedCornerLength - CornerLength) <= 0.01f
				&& ValidateFails2 == 0;
			Detail = FString::Printf(TEXT("landed=%d loaded=%d buildings %d->%d links %d->%d corner belts=%d length %.2f->%.2f validate=%d"),
				bSaveLanded ? 1 : 0, bLoaded ? 1 : 0,
				SavedBuildingCount, B->Count(), SavedLinkCount, L->GetLinks().Num(), CornerBelts,
				CornerLength, LoadedCornerLength, ValidateFails2);
		}
		R.Record(TEXT("save/load"), bOk, Detail);
	}

	//--- 9. demolish cascade: splitter removal drops exactly its touching belts ---
	bool bDemolishOk = false;
	bool bUndoOk = false;
	int32 PreBuildings = -1;
	int32 PreLinks = -1;
	FString DemolishDetail = TEXT("setup failed");
	FString UndoDetail = TEXT("demolish failed — undo skipped");
	UPlacementComponent* Placement = nullptr;
	{
		int32 SplitterId = INDEX_NONE;
		if (bSetupOk)
		{
			for (const FBuildingInstance& Inst : B->GetAll())
			{
				if (Inst.Type == FSimGameplayTags::Building_Splitter()) { SplitterId = Inst.Id; break; }
			}
			if (SplitterId == INDEX_NONE) DemolishDetail = TEXT("no splitter found");
		}

		if (SplitterId != INDEX_NONE)
		{
			PreBuildings = B->Count();
			PreLinks = L->GetLinks().Num();
			int32 TouchedLinks = 0;
			for (const FLink& Link : L->GetLinks())
			{
				if (Link.From == SplitterId || Link.To == SplitterId) ++TouchedLinks;
			}

			// Same PC lookup path as Cmd_Undo.
			ABuildSimPlayerController* PC = Cast<ABuildSimPlayerController>(GWorld->GetFirstPlayerController());
			Placement = PC ? PC->GetPlacement() : nullptr;
			const bool bDemolished = Placement && Placement->DemolishBuilding(SplitterId);
			const int32 NowBuildings = B->Count();
			const int32 NowLinks = L->GetLinks().Num();
			bDemolishOk = bDemolished && NowBuildings == PreBuildings - 1 && NowLinks == PreLinks - TouchedLinks;
			DemolishDetail = FString::Printf(TEXT("splitter=%d buildings %d->%d links %d->%d (touched %d)"),
				SplitterId, PreBuildings, NowBuildings, PreLinks, NowLinks, TouchedLinks);

			//--- 10. undo: roll-back restores counts and invariants ---
			if (bDemolishOk && Placement)
			{
				Placement->UndoLastDemolish();
				const int32 ValidateFails3 = RunValidationCore();
				bUndoOk = B->Count() == PreBuildings && L->GetLinks().Num() == PreLinks
					&& ValidateFails3 == 0;
				UndoDetail = FString::Printf(TEXT("buildings %d->%d links %d->%d validate=%d"),
					PreBuildings, B->Count(), PreLinks, L->GetLinks().Num(), ValidateFails3);
			}
			else if (!bDemolished)
			{
				DemolishDetail = Placement
					? DemolishDetail + TEXT(" (DemolishBuilding returned false)")
					: TEXT("no placement component (wrong player controller class?)");
			}
		}
	}
	R.Record(TEXT("demolish cascade"), bDemolishOk, DemolishDetail);
	R.Record(TEXT("undo"), bUndoOk, UndoDetail);

	//--- 11. summary fingerprint ---
	if (R.Failed == 0)
	{
		UE_LOG(LogSimSmoke, Warning, TEXT("=== SMOKE: PASS (%d/%d) ==="), R.Total, R.Total);
	}
	else
	{
		UE_LOG(LogSimSmoke, Warning, TEXT("=== SMOKE: FAIL (%d/%d failed) ==="), R.Failed, R.Total);
	}

	//--- 12. optional screenshot for visual acceptance (after the fingerprint,
	//      before exit, so the log order stays stable) ---
	bool bExitDeferred = false;
	if (bShot)
	{
		bExitDeferred = CaptureSmokeShot(R.Failed == 0, bQuit);
	}

	//--- 13. exit (headless runs pass 'quit'; shot defers it until the PNG is
	//       written — CaptureSmokeShot's ticker saves, then exits itself) ---
	if (bQuit && !bExitDeferred)
	{
		if (R.Failed == 0) FPlatformMisc::RequestExit(false);
		else               FPlatformMisc::RequestExitWithStatus(true, 7);
	}
}
