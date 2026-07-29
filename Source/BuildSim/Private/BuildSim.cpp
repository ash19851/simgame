#include "BuildSim.h"
#include "Sim/FSimConsole.h"
#include "Sim/SimGameplayTags.h"

DEFINE_LOG_CATEGORY_STATIC(LogBuildSim, Log, All);

#define LOCTEXT_NAMESPACE "FBuildSimModule"

void FBuildSimModule::StartupModule()
{
	UE_LOG(LogBuildSim, Log, TEXT("FBuildSimModule starting up"));
	FSimGameplayTags::Register();
	FSimConsole::Register();
}

void FBuildSimModule::ShutdownModule()
{
	UE_LOG(LogBuildSim, Log, TEXT("FBuildSimModule shutting down"));
	FSimConsole::Unregister();
}

#undef LOCTEXT_NAMESPACE

IMPLEMENT_MODULE(FBuildSimModule, BuildSim)
