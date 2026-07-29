using UnrealBuildTool;
using System.Collections.Generic;

public class BuildSimEditorTarget : TargetRules
{
	public BuildSimEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.AddRange(new string[] { "BuildSim" });
	}
}
