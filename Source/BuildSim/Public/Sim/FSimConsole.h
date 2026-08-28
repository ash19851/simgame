#pragma once

#include "CoreMinimal.h"

/**
 * Console command registration for the sim framework.
 * Exposes: sim.test, sim.test2, sim.test3, sim.test4, sim.speed <f>,
 *          sim.pause, sim.unpause, sim.step <n>, sim.stats, sim.save <slot>,
 *          sim.load <slot>, sim.validate, sim.recipe <id> [index],
 *          sim.goals, sim.unlockall, sim.undo, sim.money, sim.setmoney <n>,
 *          sim.smoke [steps] [quit] [shot].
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
	static void Cmd_Test3(const TArray<FString>& Args);
	static void Cmd_Test4(const TArray<FString>& Args);
	static void Cmd_Play(const TArray<FString>& Args);
	static void Cmd_Build(const TArray<FString>& Args);
	static void Cmd_Speed(const TArray<FString>& Args);
	static void Cmd_Pause(const TArray<FString>& Args);
	static void Cmd_Unpause(const TArray<FString>& Args);
	static void Cmd_Step(const TArray<FString>& Args);
	static void Cmd_Stats(const TArray<FString>& Args);
	static void Cmd_Save(const TArray<FString>& Args);
	static void Cmd_Load(const TArray<FString>& Args);
	static void Cmd_Validate(const TArray<FString>& Args);
	static void Cmd_Recipe(const TArray<FString>& Args);
	static void Cmd_Goals(const TArray<FString>& Args);
	static void Cmd_UnlockAll(const TArray<FString>& Args);
	static void Cmd_Undo(const TArray<FString>& Args);
	static void Cmd_Smoke(const TArray<FString>& Args);
	static void Cmd_Money(const TArray<FString>& Args);
	static void Cmd_SetMoney(const TArray<FString>& Args);

	/** Runs the whole scripted smoke sequence synchronously (setup -> corner
	 *  belt -> production -> validate -> save/load -> demolish + undo), logs
	 *  the PASS/FAIL fingerprint, optionally frames the camera and fires a
	 *  HighResShot (bShot), and optionally exits the process. Called by
	 *  Cmd_Smoke's deferred ticker once the world is ready. */
	static void RunSmokeSequence(int32 Steps, bool bQuit, bool bShot);

	/** Spawns (or finds) the test rig + belt renderer and runs the requested
	 *  scenario (1 = splitter demo, 2 = flow demo, 3 = multi-material demo,
	 *  4 = full parts chain demo). Shared by Cmd_Test / Cmd_Test2 /
	 *  Cmd_Test3 / Cmd_Test4. */
	static void EnsureTestRigAndRenderer(int32 Scenario);

	// Hold the created handles so we can unregister cleanly.
	static TArray<TPair<FName, IConsoleObject*>> RegisteredHandles;
};
