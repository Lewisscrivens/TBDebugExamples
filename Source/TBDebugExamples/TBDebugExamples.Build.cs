// Copyright Lewis Scrivens. All Rights Reserved.

using UnrealBuildTool;

public class TBDebugExamples : ModuleRules
{
	public TBDebugExamples(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"Slate",
			"SlateCore",
			"Engine",
			"TBDebugDraw"
		});

		PrivateDependencyModuleNames.AddRange(new string[]
		{
			"CoreUObject"
		});
	}
}