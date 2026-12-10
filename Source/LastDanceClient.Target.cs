
using UnrealBuildTool;
using System.Collections.Generic;

public class LastDanceClientTarget : TargetRules
{
    public LastDanceClientTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Client;
        DefaultBuildSettings = BuildSettingsVersion.V7;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_8;
		ExtraModuleNames.Add("LastDance");
    }
}