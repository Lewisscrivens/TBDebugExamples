// Copyright Lewis Scrivens. All Rights Reserved.

using UnrealBuildTool;
using System.Collections.Generic;

public class TBDebugExamplesEditorTarget : TargetRules
{
	public TBDebugExamplesEditorTarget( TargetInfo Target) : base(Target)
	{
		Type = TargetType.Editor;
		DefaultBuildSettings = BuildSettingsVersion.V8;
		IncludeOrderVersion = EngineIncludeOrderVersion.Unreal5_9;
		ExtraModuleNames.Add("TBDebugExamples");
	}
}
