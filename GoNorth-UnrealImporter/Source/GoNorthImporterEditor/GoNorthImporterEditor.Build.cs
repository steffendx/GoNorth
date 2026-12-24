using UnrealBuildTool;
public class GoNorthImporterEditor : ModuleRules
{
	public GoNorthImporterEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "Json", "JsonUtilities", "GoNorthImporter" });
		PrivateDependencyModuleNames.AddRange(new string[] { "AssetTools", "UnrealEd", "EditorStyle", "Slate", "SlateCore", "DesktopPlatform" });
	}
}
