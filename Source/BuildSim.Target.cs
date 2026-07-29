using UnrealBuildTool;
using System.Collections.Generic;

public class BuildSimTarget : TargetRules
{
	public BuildSimTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.AddRange(new string[] { "BuildSim" });
	}
}
