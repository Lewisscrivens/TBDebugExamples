// Copyright Lewis Scrivens. All Rights Reserved.

#include "TBDebugExamplesWindows.h"

#include <Engine/World.h>
#include <GameFramework/Pawn.h>
#include <Kismet/GameplayStatics.h>

THIRD_PARTY_INCLUDES_START
#include <implot3d.h>
THIRD_PARTY_INCLUDES_END

#include <Library/TBDebugLibrary.h>
#include <Library/TBDebugWidgetLibrary.h>
#include <Managers/TBDebugWatchManager.h>
#include <Utils/TBDebugUtils.h>

#include <TBDebugExamplesEnemy.h>
#include <TBDebugExamplesHealthComponent.h>

#include "TBDebugExamplesSubsystem.h"

UTBDebugExamplesWindow_Enemies::UTBDebugExamplesWindow_Enemies()
{
	WindowSettings.WindowTitle = "Enemies";
	WindowSettings.MenuTitle = "Enemies";
	WindowSettings.MenuCategory = "Examples";
	WindowSettings.MenuTooltip = "Every enemy in the level";
	WindowSettings.MenuPriority = 200;
	WindowSettings.WindowSize = FVector2D(700.0, 400.0);
	WindowSettings.bAllowMultipleInstances = false;
}

void UTBDebugExamplesWindow_Enemies::DrawWindowContents()
{
	UTBDebugExamplesSubsystem* const ExamplesSubsystem = UTBDebugExamplesSubsystem::GetFromWorld(GetWorld());
	if (!IsValid(ExamplesSubsystem))
	{
		return;
	}
	
	if (ImGui::Button(ICON_FA_PLUS))
	{
		ExamplesSubsystem->SpawnEnemies();
	}
	ImGui::HoveredTooltip("Spawn a ring of enemies around the player.");
	
	ImGui::SameLine();
	if (ImGui::Button(ICON_FA_SKULL))
	{
		ExamplesSubsystem->KillEnemies();
	}
	ImGui::HoveredTooltip("Kill every enemy in the level.");
	
	const TArray<ATBDebugExamplesEnemy*> Enemies = ATBDebugExamplesEnemy::GetEnemies(GetWorld());
	
	ImGui::SameLine();
	ImGui::TextDisabled("%i alive", Enemies.Num());
	
	if (ImGui::BeginTable("##EnemiesTable", 4, FTBDebugUtils::DebugTableFlags | ImGuiTableFlags_ScrollY))
	{
		ImGui::TableSetupScrollFreeze(0, 1);
		ImGui::TableSetupColumn("Name");
		ImGui::TableSetupColumn("Health");
		ImGui::TableSetupColumn("Distance", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoResize);
		ImGui::TableSetupColumn("", ImGuiTableColumnFlags_WidthFixed | ImGuiTableColumnFlags_NoResize);
		ImGui::TableHeadersRow();
		
		for (ATBDebugExamplesEnemy* const Enemy : Enemies)
		{
			DrawEnemyRow(Enemy);
		}
		
		ImGui::EndTable();
	}
}

void UTBDebugExamplesWindow_Enemies::DrawEnemyRow(ATBDebugExamplesEnemy* InEnemy)
{
	IMGUI_ID_SCOPE(InEnemy);
	
	UTBDebugExamplesHealthComponent* const HealthComponent = InEnemy->GetHealthComponent();
	const APawn* const PlayerPawn = FTBDebugLibrary::GetLocalPawn();
	
	// This opens UTBDebugExamplesWindow_Enemy, as it's the closest object window for the enemy's class.
	ImGui::TableNextRowFirstColumn();
	FTBDebugWidgetLibrary::DrawObjectButton(InEnemy);
	
	// This uses the draw function that was registered in TBDebugExamplesDebug.cpp.
	ImGui::TableNextColumn();
	FTBDebugWidgetLibrary::DrawObjectPropertyByName(HealthComponent, "Health");
	
	ImGui::TableNextColumn();
	if (IsValid(PlayerPawn))
	{
		ImGui::TextAligned("%.1f m", InEnemy->GetDistanceTo(PlayerPawn) / 100.0f);
	}
	
	ImGui::TableNextColumn();
	if (ImGui::Button(ICON_FA_HEART))
	{
		HealthComponent->Heal();
	}
	ImGui::HoveredTooltip("Heal this enemy.");
	
	ImGui::SameLine();
	if (ImGui::Button(ICON_FA_SKULL))
	{
		HealthComponent->Kill();
	}
	ImGui::HoveredTooltip("Kill this enemy.");
}

void UTBDebugExamplesWindow_Enemy::DrawWindowTabs()
{
	ATBDebugExamplesEnemy* const Enemy = GetTypedObject<ATBDebugExamplesEnemy>();
	if (IsValid(Enemy) && ImGui::BeginTabItem("Enemy"))
	{
		DrawEnemyTab(Enemy);
		ImGui::EndTabItem();
	}
	
	Super::DrawWindowTabs();
}

UClass* UTBDebugExamplesWindow_Enemy::GetObjectClassType() const
{
	return ATBDebugExamplesEnemy::StaticClass();
}

void UTBDebugExamplesWindow_Enemy::DrawEnemyTab(ATBDebugExamplesEnemy* InEnemy)
{
	UTBDebugExamplesHealthComponent* const HealthComponent = InEnemy->GetHealthComponent();
	
	{
		IMGUI_DISABLE_CONDITION_SCOPE(bReadObjectOnly);
		
		if (ImGui::Button("Damage"))
		{
			UGameplayStatics::ApplyDamage(InEnemy, 25.0f, nullptr, nullptr, nullptr);
		}
		ImGui::HoveredTooltip("Take 25 health from this enemy.");
		
		ImGui::SameLine();
		if (ImGui::Button("Heal"))
		{
			HealthComponent->Heal();
		}
		
		ImGui::SameLine();
		if (ImGui::Button("Kill"))
		{
			HealthComponent->Kill();
		}
	}
	
	ImGui::SameLine();
	if (ImGui::Button("Watch Health"))
	{
		UTBDebugWatchManager* const WatchManager = FTBDebugLibrary::GetWatchManager();
		if (IsValid(WatchManager))
		{
			WatchManager->AddWatchProperty(HealthComponent, "Health.Current", true);
		}
	}
	ImGui::HoveredTooltip("Record this enemy's health in the Watch window.");
	
	if (ImGui::BeginTable("##EnemyTable", 2, FTBDebugUtils::DebugTableFlags))
	{
		FTBDebugWidgetLibrary::BeginDetailsRow("Health");
		FTBDebugWidgetLibrary::DrawObjectPropertyByName(HealthComponent, "Health", bReadObjectOnly);
		
		FTBDebugWidgetLibrary::BeginDetailsRow("Move Speed");
		FTBDebugWidgetLibrary::DrawObjectPropertyByName(InEnemy, "MoveSpeed", bReadObjectOnly);
		
		FTBDebugWidgetLibrary::BeginDetailsRow("Sight Range");
		FTBDebugWidgetLibrary::DrawObjectPropertyByName(InEnemy, "SightRange", bReadObjectOnly);
		
		FTBDebugWidgetLibrary::DrawDetailsRow("Sees Player", BOOL_STRING(InEnemy->SeesPlayer()));
		
		ImGui::EndTable();
	}
}

UTBDebugExamplesWindow_PlayerHistory::UTBDebugExamplesWindow_PlayerHistory()
{
	WindowSettings.WindowTitle = "Player History";
	WindowSettings.MenuTitle = "Player History";
	WindowSettings.MenuCategory = "Examples";
	WindowSettings.MenuTooltip = "3D graph of where the local player has been";
	WindowSettings.MenuPriority = 190;
	WindowSettings.WindowSize = FVector2D(700.0, 700.0);
	WindowSettings.bAllowMultipleInstances = false;
}

void UTBDebugExamplesWindow_PlayerHistory::OnWorldDestroy(UWorld* InWorld)
{
	Super::OnWorldDestroy(InWorld);
	
	LocationHistory = TTBImGuiRingBuffer<FVector>(MaxLocations);
}

void UTBDebugExamplesWindow_PlayerHistory::TickWindow(float DeltaSeconds)
{
	Super::TickWindow(DeltaSeconds);
	
	// This is done here instead of when drawing, so the player is still tracked while the debugger is hidden.
	const APawn* const PlayerPawn = FTBDebugLibrary::GetLocalPawn();
	if (!IsValid(PlayerPawn))
	{
		return;
	}
	
	// Have to move at least 1 unit to plot a new point on the graph.
	const FVector PlayerLocation = PlayerPawn->GetActorLocation();
	if (LocationHistory.Num() == 0 || !PlayerLocation.Equals(LastPlayerLocation, 1.0))
	{
		LocationHistory.AddElement(PlayerLocation);
		LastPlayerLocation = PlayerLocation;
	}
}

void UTBDebugExamplesWindow_PlayerHistory::DrawWindowContents()
{
	if (LocationHistory.Num() == 0)
	{
		return;
	}
	
	if (ImPlot3D::BeginPlot("##PlayerHistoryPlot", ImVec2(-1.0f, -1.0f), ImPlot3DFlags_Equal))
	{
		// ImPlot3D is right-handed and Unreal is left-handed, so without inverting an axis the graph is mirrored.
		ImPlot3D::SetupAxes("X", "Y", "Z", ImPlot3DAxisFlags_None, ImPlot3DAxisFlags_Invert, ImPlot3DAxisFlags_None);
		
		constexpr double AxisRange = 1500.0;
		ImPlot3D::SetupAxesLimits(
			LastPlayerLocation.X - AxisRange, LastPlayerLocation.X + AxisRange,
			LastPlayerLocation.Y - AxisRange, LastPlayerLocation.Y + AxisRange,
			LastPlayerLocation.Z - AxisRange, LastPlayerLocation.Z + AxisRange);
		
		// Draw the player's trail.
		{
			ImPlot3DSpec TrailSpec;
			TrailSpec.LineColor = ImGui::ToImVec4(FColor::Red);
			TrailSpec.LineWeight = 2.0f;
			TrailSpec.Offset = LocationHistory.GetWriteOffset();
			TrailSpec.Stride = sizeof(FVector);
			
			const FVector* const Locations = LocationHistory.GetData();
			ImPlot3D::PlotLine("Location History", &Locations->X, &Locations->Y, &Locations->Z, LocationHistory.Num(), TrailSpec);
		}
		
		// Draw a wireframe box around the player.
		const APawn* const PlayerPawn = FTBDebugLibrary::GetLocalPawn();
		if (IsValid(PlayerPawn))
		{
			// The two corners of each edge, in the order that FBox::GetVertices returns them.
			static const int32 EdgeCorners[24] =
			{
				0, 1,	0, 2,	0, 3,	1, 5,
				1, 6,	2, 4,	2, 6,	3, 4,
				3, 5,	4, 7,	5, 7,	6, 7
			};
			
			FVector Corners[8];
			PlayerPawn->CalculateComponentsBoundingBoxInLocalSpace().GetVertices(Corners);
			
			FVector EdgePoints[24];
			for (int32 i = 0; i < 24; i++)
			{
				EdgePoints[i] = PlayerPawn->GetActorTransform().TransformPosition(Corners[EdgeCorners[i]]);
			}
			
			ImPlot3DSpec BoxSpec;
			BoxSpec.LineColor = ImGui::ToImVec4(FColor::Blue);
			BoxSpec.LineWeight = 1.5f;
			BoxSpec.Stride = sizeof(FVector);
			BoxSpec.Flags = ImPlot3DLineFlags_Segments;
			ImPlot3D::PlotLine("Local Player", &EdgePoints[0].X, &EdgePoints[0].Y, &EdgePoints[0].Z, 24, BoxSpec);
		}
		
		ImPlot3D::EndPlot();
	}
}
