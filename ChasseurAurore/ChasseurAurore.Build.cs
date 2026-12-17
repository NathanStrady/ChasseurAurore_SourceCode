// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class ChasseurAurore : ModuleRules
{
	public ChasseurAurore(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { 
			"Core", 
			"CoreUObject", 
			"Engine",
			"CommonUI",
			"CommonInput",
			"CommonGame",
			"GameplayTags",
			"UMG",
			"Slate",
			"SlateCore",
			"InputCore", 
			"EnhancedInput", 
			"TurnBasedBattleSystem",
			"DeveloperSettings", 
			"GridSystem",
			"GameplayTasks"
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
