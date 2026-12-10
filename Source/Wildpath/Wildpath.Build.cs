// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class Wildpath : ModuleRules
{
	public Wildpath(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] {
			"Core",
			"CoreUObject",
			"Engine",
			"InputCore",
			"EnhancedInput",
			"AIModule",
			"StateTreeModule",
			"GameplayStateTreeModule",
			"UMG",
			"Slate"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"Wildpath",
			"Wildpath/Variant_Platforming",
			"Wildpath/Variant_Platforming/Animation",
			"Wildpath/Variant_Combat",
			"Wildpath/Variant_Combat/AI",
			"Wildpath/Variant_Combat/Animation",
			"Wildpath/Variant_Combat/Gameplay",
			"Wildpath/Variant_Combat/Interfaces",
			"Wildpath/Variant_Combat/UI",
			"Wildpath/Variant_SideScrolling",
			"Wildpath/Variant_SideScrolling/AI",
			"Wildpath/Variant_SideScrolling/Gameplay",
			"Wildpath/Variant_SideScrolling/Interfaces",
			"Wildpath/Variant_SideScrolling/UI"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
