// Copyright Lewis Scrivens. All Rights Reserved.

using UnrealBuildTool;

public class TBDebugExamplesDebug : ModuleRules
{
	public TBDebugExamplesDebug(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core",
			"CoreUObject",
			"Engine",
			"TBDebug",
			"TBImGui",
			"TBDebugExamples"
		});
	}
}
