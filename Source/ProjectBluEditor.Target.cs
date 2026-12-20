using UnrealBuildTool;

public class ProjectBluEditorTarget : TargetRules
{
    public ProjectBluEditorTarget(TargetInfo Target) : base(Target)
    {
        Type = TargetType.Editor;
        DefaultBuildSettings = BuildSettingsVersion.V8;
        IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
        ExtraModuleNames.Add("ProjectBlu");
    }
}
