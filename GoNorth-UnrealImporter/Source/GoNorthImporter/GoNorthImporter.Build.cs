using UnrealBuildTool;
public class GoNorthImporter : ModuleRules
{
	public GoNorthImporter(ReadOnlyTargetRules Target) : base(Target)
	{
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine" });
	}
}
