// BuildSim.Target.cs
// Game target for the BuildSim project (UE 5.8).

using UnrealBuildTool;
using System.Collections.Generic;

public class BuildSimTarget : TargetRules
{
	public BuildSimTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		ExtraModuleNames.AddRange(new string[] { "BuildSim" });
	}
}
