// Copyright Lewis Scrivens. All Rights Reserved.

#pragma once

#include <TBImGuiTypes.h>

#include <Windows/TBDebugWindow_Base.h>
#include <Windows/Core/TBDebugWindow_Object.h>

#include "TBDebugExamplesWindows.generated.h"

class ATBDebugExamplesEnemy;

/// @brief Example of a window, which lists every enemy in the level.
/// @note Windows are found and added to the menu bar automatically.
UCLASS(MinimalAPI)
class UTBDebugExamplesWindow_Enemies : public UTBDebugWindow_Base
{
	GENERATED_BODY()
	
public:
	
	UTBDebugExamplesWindow_Enemies();
	
	/// Begin UTBDebugWindow_Base Override
	virtual void DrawWindowContents() override;
	/// End UTBDebugWindow_Base Override
	
protected:
	
	/// @brief Draw the name, health and distance of an enemy, with buttons to heal and kill it.
	void DrawEnemyRow(ATBDebugExamplesEnemy* InEnemy);
};

/// @brief Example of an object window, which adds a tab when an enemy is opened.
UCLASS(MinimalAPI)
class UTBDebugExamplesWindow_Enemy : public UTBDebugWindow_Object
{
	GENERATED_BODY()
	
public:
	
	/// Begin UTBDebugWindow_Object Override
	virtual void DrawWindowTabs() override;
	virtual UClass* GetObjectClassType() const override;
	/// End UTBDebugWindow_Object Override
	
protected:
	
	/// @brief Draw buttons to hurt, heal, kill and watch an enemy, with its details below them.
	void DrawEnemyTab(ATBDebugExamplesEnemy* InEnemy);
};

/// @brief Example of a 3D graph, which plots where the local player has been using ImPlot3D.
UCLASS(MinimalAPI)
class UTBDebugExamplesWindow_PlayerHistory : public UTBDebugWindow_Base
{
	GENERATED_BODY()
	
public:
	
	UTBDebugExamplesWindow_PlayerHistory();
	
	/// Begin UTBDebugWindow_Base Override
	virtual void OnWorldDestroy(UWorld* InWorld) override;
	virtual void TickWindow(float DeltaSeconds) override;
	virtual void DrawWindowContents() override;
	/// End UTBDebugWindow_Base Override
	
private:
	
	/// How many locations are kept before the oldest is replaced.
	static constexpr int32 MaxLocations = 2048;
	
	TTBImGuiRingBuffer<FVector> LocationHistory = TTBImGuiRingBuffer<FVector>(MaxLocations);
	FVector LastPlayerLocation = FVector::ZeroVector;
};
