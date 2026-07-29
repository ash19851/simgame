// SimConsole.cpp
// Implementation of the sim console cvars.

#include "Sim/SimConsole.h"

// Static cvar definitions. TAutoConsoleVariable registers itself with the
// IConsoleSystem on construction, so Register()/Unregister() are essentially
// no-ops kept for symmetry / future manual registration.
TAutoConsoleVariable<float>  FSimConsoleVars::CVarSimTimeScale(
	TEXT("BuildSim.SimTimeScale"),
	1.0f,
	TEXT("Master time-scale multiplier applied to every sim tick (1.0 = realtime).\n")
	TEXT("0 freezes the sim; >1 fast-forwards."),
	ECVF_Default);

TAutoConsoleVariable<int32>  FSimConsoleVars::CVarSimTicksPerFrame(
	TEXT("BuildSim.SimTicksPerFrame"),
	0,
	TEXT("If > 0, force exactly N sim ticks per engine frame (overrides time-based stepping)."),
	ECVF_Default);

TAutoConsoleVariable<int32>  FSimConsoleVars::CVarSimVerboseLog(
	TEXT("BuildSim.SimVerboseLog"),
	0,
	TEXT("Enable verbose sim logging (per-tick building/economy/logistics dumps)."),
	ECVF_Default);

namespace BuildSim
{
	void FSimConsole::Register()
	{
		// TAutoConsoleVariables self-register on static init. This hook is kept
		// for explicit, ordered future registration (e.g. custom IConsoleVariable
		// objects created with IConsoleManager::RegisterConsoleVariable).
		UE_LOG(LogTemp, Verbose, TEXT("[BuildSim] SimConsole registered."));
	}

	void FSimConsole::Unregister()
	{
		UE_LOG(LogTemp, Verbose, TEXT("[BuildSim] SimConsole unregistered."));
	}
}
