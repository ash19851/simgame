// BuildSimEditor.Target.cs
// Editor target for the BuildSim project (UE 5.8).

using UnrealBuildTool;
using System.Collections.Generic;

public class BuildSimEditorTarget : TargetRules
{
	public BuildSimEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		ExtraModuleNames.AddRange(new string[] { "BuildSim" });
	}
}
