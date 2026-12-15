using UnrealBuildTool;

public class OSSW_ArenaShooter : ModuleRules
{
	public OSSW_ArenaShooter(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });
		PrivateDependencyModuleNames.Add("ApplicationCore"); // clipboard
	}
}
