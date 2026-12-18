using UnrealBuildTool;

public class Jam_Hubbers : ModuleRules
{
	public Jam_Hubbers(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
		PublicIncludePaths.Add(ModuleDirectory);

		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", "CoreUObject", "ApplicationCore", "Engine", "InputCore", "EnhancedInput",
			"GameplayTags", "DeveloperSettings", "UMG", "Slate", "SlateCore"
		});
	}
}
