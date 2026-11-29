using UnrealBuildTool;
using System.Collections.Generic;

public class RavenStrikeEditorTarget : TargetRules
{
    public RavenStrikeEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V5;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_0;

        ExtraModuleNames.Add("RavenStrike");
    }
}
