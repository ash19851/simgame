#pragma once

#include "CoreMinimal.h"

/**
 * Console command registration for the sim framework.
 * Exposes: sim.test, sim.speed <f>, sim.pause, sim.unpause, sim.step <n>,
 *          sim.stats, sim.save <slot>, sim.load <slot>.
 *
 * Registered by FBuildSimModule::StartupModule via IConsoleManager.
 * These are intentionally tiny and self-contained so they can be dropped or
 * replaced by real UI without touching subsystem code.
 */
class FSimConsole
{
public:
	static void Register();
	static void Unregister();

private:
	static void Cmd_Test(const TArray<FString>& Args);
	static void Cmd_Test2(const TArray<FString>& Args);
	static void Cmd_Play(const TArray<FString>& Args);
	static void Cmd_Build(const TArray<FString>& Args);
	static void Cmd_Speed(const TArray<FString>& Args);
	static void Cmd_Pause(const TArray<FString>& Args);
	static void Cmd_Unpause(const TArray<FString>& Args);
	static void Cmd_Step(const TArray<FString>& Args);
	static void Cmd_Stats(const TArray<FString>& Args);
	static void Cmd_Save(const TArray<FString>& Args);
	static void Cmd_Load(const TArray<FString>& Args);

	/** Spawns (or finds) the test rig + belt renderer and runs the requested
	 *  scenario. Shared by Cmd_Test / Cmd_Test2. */
	static void EnsureTestRigAndRenderer(bool bRunFlowTest);

	// Hold the created handles so we can unregister cleanly.
	static TArray<TPair<FName, IConsoleObject*>> RegisteredHandles;
};
