using UnrealBuildTool;
using System.Collections.Generic;

public class RavenStrikeTarget : TargetRules
{
    public RavenStrikeTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Game;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_0;

        ExtraModuleNames.Add("RavenStrike");
    }
}
