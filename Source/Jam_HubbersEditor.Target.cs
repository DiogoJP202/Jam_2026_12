using UnrealBuildTool;

public class Jam_HubbersEditorTarget : TargetRules
{
	public Jam_HubbersEditorTarget(TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V6;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_7;
		ExtraModuleNames.Add("Jam_Hubbers");
	}
}
