#include "Sim/FSimConsole.h"
#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/USimSaveGame.h"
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
	AddCmd(TEXT("sim.play"),    TEXT("Enable player interaction (placement + toolbar + renderers)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Play));
	AddCmd(TEXT("sim.build"),   TEXT("sim.build <miner|belt|factory|splitter|sink|none|connect>"),   FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Build));
	AddCmd(TEXT("sim.speed"),   TEXT("sim.speed <float>  set sim speed (0..20)"),                  FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Speed));
	AddCmd(TEXT("sim.pause"),   TEXT("Pause the simulation"),                                      FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Pause));
	AddCmd(TEXT("sim.unpause"), TEXT("Resume the simulation"),                                     FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Unpause));
	AddCmd(TEXT("sim.step"),    TEXT("sim.step <n>  advance n fixed steps (regardless of pause)"), FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Step));
	AddCmd(TEXT("sim.stats"),   TEXT("Print building counts and buffers"),                         FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Stats));
	AddCmd(TEXT("sim.save"),    TEXT("sim.save <slot>  save to slot (default 0)"),                 FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Save));
	AddCmd(TEXT("sim.load"),    TEXT("sim.load <slot>  load from slot (default 0)"),               FConsoleCommandWithArgsDelegate::CreateStatic(&Cmd_Load));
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
	EnsureTestRigAndRenderer(/*bRunFlowTest=*/false);
}

void FSimConsole::Cmd_Test2(const TArray<FString>& Args)
{
	EnsureTestRigAndRenderer(/*bRunFlowTest=*/true);
}

void FSimConsole::EnsureTestRigAndRenderer(bool bRunFlowTest)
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
			if (bRunFlowTest) Rig->RunFlowTest();
			else              Rig->RunTest();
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
			TEXT("Tool types: miner | belt | factory | splitter | sink | connect | none"));
		UE_LOG(LogSimFramework, Log,
			TEXT("Connect mode = TWO clicks: click source building, then click target building."));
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
	else if (A == TEXT("miner"))      Placement->SelectBuilding(FSimGameplayTags::Building_Miner());
	else if (A == TEXT("belt"))       Placement->SelectBuilding(FSimGameplayTags::Building_Belt());
	else if (A == TEXT("factory"))    Placement->SelectBuilding(FSimGameplayTags::Building_Factory());
	else if (A == TEXT("splitter"))   Placement->SelectBuilding(FSimGameplayTags::Building_Splitter());
	else if (A == TEXT("sink"))       Placement->SelectBuilding(FSimGameplayTags::Building_Sink());
	else
	{
		UE_LOG(LogSimConsole, Warning, TEXT("unknown tool: %s"), *A);
		return;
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
	Sim->SetSpeed(SG->Speed);
	Sim->SetPaused(false);
	UE_LOG(LogSimFramework, Log, TEXT("load %s -> OK (%d buildings, %d links, %d belts, t=%.2f)"),
		*SlotName, SG->Buildings.Num(), SG->Links.Num(), SG->Belts.Num(), SG->SimTime);
}
