using UnrealBuildTool;

public class ObstacleAssault : ModuleRules
{
	public ObstacleAssault(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"UMG"    // Required for UUserWidget (UWinWidget, UDeathWidget)
		});
	}
}
