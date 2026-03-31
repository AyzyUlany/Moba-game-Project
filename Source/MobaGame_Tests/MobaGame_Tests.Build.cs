// Fill out your copyright notice in the Description page of Project Settings.

using UnrealBuildTool;

public class MobaGame_Tests : ModuleRules
{
	public MobaGame_Tests(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore" });

		PrivateDependencyModuleNames.AddRange(new string[] {  });
		
		// Include Kronos as a dependency.
		PrivateDependencyModuleNames.Add("Kronos");

		// Additional includes you may need when extending certain Kronos classes.
		PrivateDependencyModuleNames.AddRange(new string[] { "OnlineSubsystem", "OnlineSubsystemUtils", "Lobby", "UMG" });
		
		// Unreal Engine 5 users should also include this module.
		PrivateDependencyModuleNames.Add("CoreOnline");

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
