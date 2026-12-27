// Copyright Lewis Scrivens. All Rights Reserved.

#pragma once

#include <Subsystems/GameInstanceSubsystem.h>

#include "TBDebugExamplesSubsystem.generated.h"

class UWorld;

class UTBDebugExamplesHealthComponent;
class UTBDebugGraphManager;
class UTBDebugMenuBarManager;
class UTBDebugSubsystem;

/// @brief Adds the example menu items and graph to the debugger.
UCLASS(MinimalAPI)
class UTBDebugExamplesSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
public:
	
	/// @brief Get the subsystem of the game instance that a world belongs to.
	static UTBDebugExamplesSubsystem* GetFromWorld(const UWorld* InWorld);
	
	/// Begin USubsystem Override
	virtual void Initialize(FSubsystemCollectionBase& InCollection) override;
	virtual void Deinitialize() override;
	/// End USubsystem Override
	
	/// @brief Spawn a ring of enemies around the local player.
	void SpawnEnemies();
	
	/// @brief Kill every enemy in the world.
	void KillEnemies();
	
protected:
	
	/// @brief Add the buttons and options to the menu bar.
	void RegisterMenuItems(UTBDebugMenuBarManager* InMenuBarManager);
	
	/// @brief Add the values that can be plotted, and a graph that shows them.
	void RegisterGraphs(UTBDebugGraphManager* InGraphManager);
	
	/// @brief Called every frame before the debugger is drawn, even if it's closed.
	void HandleDebugTick(float DeltaSeconds);
	
	/// @brief Called when anything with a health component takes damage.
	void HandleDamageTaken(const UTBDebugExamplesHealthComponent* InHealthComponent, float InDamage);
	
	/// @brief Get the damage that was done in the last second.
	double GetDamagePerSecond();
	
private:
	
	/// Damage done in the last second, each with the time it was done.
	TArray<TPair<double, float>> RecentDamage;
	
	/// Stop enemies from taking damage?
	bool bInvincibleEnemies = false;
	
	TWeakObjectPtr<UTBDebugSubsystem> DebugSubsystemWeak = nullptr;
};
