using UnrealBuildTool;

public class ProcMapToolEditor : ModuleRules
{
	public ProcMapToolEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = ModuleRules.PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(
			new string[]
			{
				"Core",
				"CoreUObject",
				"Engine",
				"Slate",
				"SlateCore",
				"UMG",
				"Blutility",   
				"ProcMapTool",  
				"CommonUI"    
			}
		);

		PrivateDependencyModuleNames.AddRange(
			new string[]
			{
				"InputCore",
				"UMGEditor",
				"ScriptableEditorWidgets"
			}
		);
	}
}