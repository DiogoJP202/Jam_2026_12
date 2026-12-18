using UnrealBuildTool;

public class Jam_HubbersTarget : TargetRules
{
	public Jam_HubbersTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Game;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("Jam_Hubbers");
	}
}
