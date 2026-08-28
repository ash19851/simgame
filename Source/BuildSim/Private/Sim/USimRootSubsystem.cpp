#include "Sim/USimRootSubsystem.h"
#include "Sim/UBuildingSubsystem.h"
#include "Sim/UEconomySubsystem.h"
#include "Sim/ULogisticsSubsystem.h"
#include "Sim/UProgressionSubsystem.h"
#include "Sim/UCurrencySubsystem.h"
#include "Sim/UOreFieldSubsystem.h"
#include "Sim/USimSaveGame.h"

#include "Engine/GameInstance.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"

DEFINE_LOG_CATEGORY_STATIC(LogSimRoot, Log, All);

void USimRootSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	UE_LOG(LogSimRoot, Log, TEXT("USimRootSubsystem::Initialize"));

	Buildings  = Collection.InitializeDependency<UBuildingSubsystem>();
	Economy    = Collection.InitializeDependency<UEconomySubsystem>();
	Logistics  = Collection.InitializeDependency<ULogisticsSubsystem>();
	Progression = Collection.InitializeDependency<UProgressionSubsystem>();
	Currency   = Collection.InitializeDependency<UCurrencySubsystem>();
	OreField   = Collection.InitializeDependency<UOreFieldSubsystem>();

	check(Buildings && Economy && Logistics && Progression && Currency && OreField);

	bInitialized = true;
	bIsTicking = true;
}

void USimRootSubsystem::Deinitialize()
{
	bIsTicking = false;
	bInitialized = false;
}

USimRootSubsystem* USimRootSubsystem::Get(const UObject* WorldContext)
{
	if (!WorldContext) return nullptr;
	if (const UWorld* World = GEngine->GetWorldFromContextObject(WorldContext, EGetWorldErrorMode::LogAndReturnNull))
	{
		if (UGameInstance* GI = World->GetGameInstance())
		{
			return GI->GetSubsystem<USimRootSubsystem>();
		}
	}
	return nullptr;
}

void USimRootSubsystem::Tick(float DeltaTime)
{
	if (!bInitialized || bPaused) return;

	// Convert render dt -> sim dt accumulation at the current speed.
	// Speed multiplies accumulation, NOT dt, so each step is always exactly SimDt.
	Accumulator += DeltaTime * Speed;

	int32 Steps = 0;
	while (Accumulator >= SimDt && Steps < MaxStepsPerFrame)
	{
		StepSimulation(SimDt);
		Accumulator -= SimDt;
		++Steps;
	}

	// If we hit the clamp, drop the backlog rather than spiralling.
	if (Steps >= MaxStepsPerFrame)
	{
		Accumulator = 0.f;
		UE_LOG(LogSimRoot, Verbose, TEXT("Sim stepped the per-frame clamp (%d); discarding backlog."), MaxStepsPerFrame);
	}

	if (Steps > 0)
	{
		OnTicked.Broadcast();
	}
}

void USimRootSubsystem::StepSimulation(float Dt)
{
	SimTime += Dt;

	if (Economy)     Economy->Tick(Dt);
	if (Logistics)   Logistics->Tick(Dt);
	if (Progression) Progression->Tick(Dt);
	if (Currency)    Currency->TickFromSim(Dt);
}

void USimRootSubsystem::StepOnce()
{
	StepSimulation(SimDt);
	OnTicked.Broadcast();
}

void USimRootSubsystem::AdvanceBy(float SimSeconds, bool bFireEvents)
{
	const float Epsilon = 1e-4f;
	while (SimSeconds > Epsilon)
	{
		StepSimulation(SimDt);
		SimSeconds -= SimDt;
	}
	if (bFireEvents) OnTicked.Broadcast();
}

void USimRootSubsystem::SetPaused(bool bInPaused)
{
	if (bPaused == bInPaused) return;
	bPaused = bInPaused;
	OnPausedChanged.Broadcast();
}

void USimRootSubsystem::SetSpeed(float NewSpeed)
{
	float Clamped = FMath::Clamp(NewSpeed, 0.f, 20.f);
	if (!FMath::IsNearlyEqual(Speed, Clamped))
	{
		Speed = Clamped;
		OnSpeedChanged.Broadcast(Speed);
	}
}
