using UnrealBuildTool;

public class OSSW_ArenaShooterTarget : TargetRules
{
	public OSSW_ArenaShooterTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;
		ExtraModuleNames.Add("OSSW_ArenaShooter");
	}
}
