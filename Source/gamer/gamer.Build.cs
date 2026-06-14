// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class gamer : ModuleRules
{
	public gamer(ReadOnlyTargetRules Target) : base(Target)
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
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[] { });

		PublicIncludePaths.AddRange(new string[] {
			"gamer",
			"gamer/Variant_Horror",
			"gamer/Variant_Horror/UI",
			"gamer/Variant_Shooter",
			"gamer/Variant_Shooter/AI",
			"gamer/Variant_Shooter/UI",
			"gamer/Variant_Shooter/Weapons",
			"gamer/ResourceGame"
		});

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });

		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
