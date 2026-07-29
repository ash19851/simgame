// SimConsole.h
// FSimConsole: registers and owns the IConsoleVariable (cvar) handles used to
// tweak the sim at runtime. Created/unregistered alongside the module.

#pragma once

#include "CoreMinimal.h"

struct FSimConsoleVars
{
	/** Master sim tick rate multiplier (1.0 = normal). */
	static TAutoConsoleVariable<float> CVarSimTimeScale;
	/** If > 0, force the sim to step a fixed number of ticks per frame. */
	static TAutoConsoleVariable<int32> CVarSimTicksPerFrame;
	/** Toggle verbose sim logging. */
	static TAutoConsoleVariable<int32> CVarSimVerboseLog;
};

namespace BuildSim
{
	struct FSimConsole
	{
		/** Register all cvars. Safe to call once at module startup. */
		static void Register();

		/** Unregister cvars (releases our handles). */
		static void Unregister();
	};
}
