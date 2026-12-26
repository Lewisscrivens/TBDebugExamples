// Copyright Lewis Scrivens. All Rights Reserved.

using UnrealBuildTool;

public class TBDebugExamplesEditor : ModuleRules
{
	public TBDebugExamplesEditor(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"Slate",
			"SlateCore"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"CoreUObject",
			"Engine",
			"UnrealEd"
		});
	}
}