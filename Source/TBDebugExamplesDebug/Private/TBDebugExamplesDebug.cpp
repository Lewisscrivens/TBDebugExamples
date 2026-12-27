// Copyright Lewis Scrivens. All Rights Reserved.

#include "TBDebugExamplesDebug.h"

#include <Library/TBDebugPropertyLibrary.h>

#include <TBDebugExamplesHealthComponent.h>

IMPLEMENT_MODULE(FTBDebugExamplesDebugModule, TBDebugExamplesDebug);

/// @brief Draw health as a bar, which can be dragged to change it.
/// @returns True if the health was changed, false otherwise.
static bool DrawHealth(void* InValue, bool bReadOnly)
{
	FTBDebugExamplesHealth& Health = *static_cast<FTBDebugExamplesHealth*>(InValue);
	const float Percent = Health.GetPercent();
	
	const ImVec2 BarLocation = ImGui::GetCursorScreenPos();
	const float BarWidth = FMath::Max(ImGui::GetContentRegionAvail().x, 1.0f);
	
	ImGui::PushStyleColor(ImGuiCol_PlotHistogram, ImGui::ToImVec4(FMath::Lerp(FLinearColor::Red, FLinearColor::Green, Percent)));
	ImGui::ProgressBar(Percent, ImVec2(BarWidth, 0.0f), ImGui::FormatTemp("%.0f / %.0f", Health.Current, Health.Max));
	ImGui::PopStyleColor();
	
	if (bReadOnly)
	{
		return false;
	}
	
	// A progress bar can't be clicked, so put a button that can't be seen on top of it.
	ImGui::SetCursorScreenPos(BarLocation);
	ImGui::InvisibleButton("##Health", ImVec2(BarWidth, ImGui::GetFrameHeight()));
	ImGui::HoveredTooltip("Drag to change the health.");
	
	if (!ImGui::IsItemActive())
	{
		return false;
	}
	
	Health.Current = FMath::Clamp((ImGui::GetMousePos().x - BarLocation.x) / BarWidth, 0.0f, 1.0f) * Health.Max;
	return true;
}

void FTBDebugExamplesDebugModule::StartupModule()
{
	FTBDebugPropertyLibrary::RegisterDrawFunction<FTBDebugExamplesHealth>(&DrawHealth);
}

void FTBDebugExamplesDebugModule::ShutdownModule()
{
	FTBDebugPropertyLibrary::UnregisterDrawFunction<FTBDebugExamplesHealth>();
}
