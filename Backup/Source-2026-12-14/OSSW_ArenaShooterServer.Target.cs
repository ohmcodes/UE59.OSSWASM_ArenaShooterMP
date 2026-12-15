using UnrealBuildTool;

public class OSSW_ArenaShooterServerTarget : TargetRules
{
	public OSSW_ArenaShooterServerTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Server;
		DefaultBuildSettings = BuildSettingsVersion.Latest;
		IncludeOrderVersion = EngineIncludeOrderVersion.Latest;

        BuildEnvironment = TargetBuildEnvironment.Unique;
        bUseLoggingInShipping = true;
        
		ExtraModuleNames.Add("OSSW_ArenaShooter");
	}
}
