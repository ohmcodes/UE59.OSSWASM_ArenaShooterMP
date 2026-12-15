using UnrealBuildTool;

public class OSSW_ArenaShooterEditorTarget : TargetRules
{
	public OSSW_ArenaShooterEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("OSSW_ArenaShooter");
	}
}
