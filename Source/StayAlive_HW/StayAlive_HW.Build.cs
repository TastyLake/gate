// Copyright Epic Games, Inc. All Rights Reserved.

using UnrealBuildTool;

public class StayAlive_HW : ModuleRules
{
	public StayAlive_HW(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

		PublicDependencyModuleNames.AddRange(new string[] { "Core", "CoreUObject", "Engine", "InputCore", "EnhancedInput", "UMG" });
	}
}
