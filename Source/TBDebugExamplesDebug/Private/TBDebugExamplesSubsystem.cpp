// Copyright Lewis Scrivens. All Rights Reserved.

#include "TBDebugExamplesSubsystem.h"

#include <Engine/GameInstance.h>
#include <Engine/World.h>
#include <GameFramework/Pawn.h>
#include <GameFramework/PlayerController.h>

#include <Managers/TBDebugGraphManager.h>
#include <Managers/TBDebugMenuBarManager.h>
#include <Subsystems/TBDebugSubsystem.h>

#include <TBDebugExamplesEnemy.h>
#include <TBDebugExamplesHealthComponent.h>

static const FString ExamplesCategory = "Examples";

static const FName EnemiesAliveSource = "Enemies Alive";
static const FName DamagePerSecondSource = "Damage Per Second";

UTBDebugExamplesSubsystem* UTBDebugExamplesSubsystem::GetFromWorld(const UWorld* InWorld)
{
	const UGameInstance* const GameInstance = IsValid(InWorld) ? InWorld->GetGameInstance() : nullptr;
	return IsValid(GameInstance) ? GameInstance->GetSubsystem<UTBDebugExamplesSubsystem>() : nullptr;
}

void UTBDebugExamplesSubsystem::Initialize(FSubsystemCollectionBase& InCollection)
{
	Super::Initialize(InCollection);
	
	// The debugger isn't initialized when there's no ImGui context, such as on a dedicated server.
	UTBDebugSubsystem* const DebugSubsystem = InCollection.InitializeDependency<UTBDebugSubsystem>();
	if (!IsValid(DebugSubsystem) || !DebugSubsystem->IsInitialized())
	{
		return;
	}
	
	DebugSubsystemWeak = DebugSubsystem;
	DebugSubsystem->OnTick().AddUObject(this, &ThisClass::HandleDebugTick);
	UTBDebugExamplesHealthComponent::OnAnyDamageTaken().AddUObject(this, &ThisClass::HandleDamageTaken);
	
	RegisterMenuItems(DebugSubsystem->GetMenuBarManager());
	RegisterGraphs(DebugSubsystem->GetGraphManager());
}

void UTBDebugExamplesSubsystem::Deinitialize()
{
	UTBDebugExamplesHealthComponent::OnAnyDamageTaken().RemoveAll(this);
	
	if (UTBDebugSubsystem* const DebugSubsystem = DebugSubsystemWeak.Get())
	{
		DebugSubsystem->OnTick().RemoveAll(this);
		
		// The sources use this subsystem, so they need to be removed before it's destroyed.
		UTBDebugGraphManager* const GraphManager = DebugSubsystem->GetGraphManager();
		if (IsValid(GraphManager))
		{
			GraphManager->UnregisterGraphSource(EnemiesAliveSource);
			GraphManager->UnregisterGraphSource(DamagePerSecondSource);
		}
	}
	
	Super::Deinitialize();
}

void UTBDebugExamplesSubsystem::SpawnEnemies()
{
	UWorld* const CurrentWorld = GetWorld();
	const APlayerController* const PlayerController = GetGameInstance()->GetFirstLocalPlayerController();
	const APawn* const PlayerPawn = IsValid(PlayerController) ? PlayerController->GetPawn() : nullptr;
	if (!IsValid(CurrentWorld) || !IsValid(PlayerPawn))
	{
		return;
	}
	
	constexpr int32 NumEnemies = 5;
	constexpr double SpawnRadius = 1000.0;
	
	const double HalfHeight = GetDefault<ATBDebugExamplesEnemy>()->GetDefaultHalfHeight();
	
	FActorSpawnParameters SpawnParameters = FActorSpawnParameters();
	SpawnParameters.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;
	
	for (int32 i = 0; i < NumEnemies; ++i)
	{
		const FRotator SpawnDirection = FRotator(0.0, 360.0 / NumEnemies * i, 0.0);
		FVector SpawnLocation = PlayerPawn->GetActorLocation() + SpawnDirection.Vector() * SpawnRadius;
		
		// Put the enemy on the ground, just high enough that the floor doesn't block it from moving.
		FHitResult GroundHit;
		if (CurrentWorld->LineTraceSingleByObjectType(GroundHit, SpawnLocation + FVector(0.0, 0.0, 500.0), SpawnLocation - FVector(0.0, 0.0, 2000.0), FCollisionObjectQueryParams(ECC_WorldStatic)))
		{
			SpawnLocation.Z = GroundHit.ImpactPoint.Z + HalfHeight + 5.0;
		}
		
		CurrentWorld->SpawnActor<ATBDebugExamplesEnemy>(SpawnLocation, FRotator::ZeroRotator, SpawnParameters);
	}
}

void UTBDebugExamplesSubsystem::KillEnemies()
{
	for (const ATBDebugExamplesEnemy* const Enemy : ATBDebugExamplesEnemy::GetEnemies(GetWorld()))
	{
		Enemy->GetHealthComponent()->Kill();
	}
}

void UTBDebugExamplesSubsystem::RegisterMenuItems(UTBDebugMenuBarManager* InMenuBarManager)
{
	if (!IsValid(InMenuBarManager))
	{
		return;
	}
	
	FTBDebugMenuItem_Button SpawnMenuItem = FTBDebugMenuItem_Button("Spawn Enemies", ExamplesCategory);
	SpawnMenuItem.SetTooltip("Spawn a ring of enemies around the player");
	SpawnMenuItem.OnButtonPressed().BindUObject(this, &ThisClass::SpawnEnemies);
	InMenuBarManager->RegisterMenuItem(SpawnMenuItem);
	
	FTBDebugMenuItem_Button KillMenuItem = FTBDebugMenuItem_Button("Kill All Enemies", ExamplesCategory);
	KillMenuItem.SetTooltip("Kill every enemy in the level");
	KillMenuItem.OnButtonPressed().BindUObject(this, &ThisClass::KillEnemies);
	InMenuBarManager->RegisterMenuItem(KillMenuItem);
	
	FTBDebugMenuItem_Config InvincibleMenuItem = FTBDebugMenuItem_Config("Invincible Enemies", ExamplesCategory, &bInvincibleEnemies);
	InvincibleMenuItem.SetTooltip("Stop enemies from taking damage");
	InMenuBarManager->RegisterMenuItem(InvincibleMenuItem);
	
	FTBDebugMenuItem_Config DrawSightMenuItem = FTBDebugMenuItem_Config("Draw Enemy Sight", ExamplesCategory, &ATBDebugExamplesEnemy::bDrawSight);
	DrawSightMenuItem.SetTooltip("Draw a line from each enemy to the player, which is red when the enemy sees them");
	InMenuBarManager->RegisterMenuItem(DrawSightMenuItem);
}

void UTBDebugExamplesSubsystem::RegisterGraphs(UTBDebugGraphManager* InGraphManager)
{
	if (!IsValid(InGraphManager))
	{
		return;
	}
	
	InGraphManager->RegisterGraphSource(EnemiesAliveSource, "", [this]
	{
		return static_cast<double>(ATBDebugExamplesEnemy::GetEnemies(GetWorld()).Num());
	});
	
	InGraphManager->RegisterGraphSource(DamagePerSecondSource, "hp/s", [this]
	{
		return GetDamagePerSecond();
	});
	
	InGraphManager->RegisterGraph(FName("Combat"), ExamplesCategory, { EnemiesAliveSource, DamagePerSecondSource });
}

void UTBDebugExamplesSubsystem::HandleDebugTick(float DeltaSeconds)
{
	// Set this every frame, so that enemies spawned after it was turned on are included.
	for (ATBDebugExamplesEnemy* const Enemy : ATBDebugExamplesEnemy::GetEnemies(GetWorld()))
	{
		Enemy->SetCanBeDamaged(!bInvincibleEnemies);
	}
}

void UTBDebugExamplesSubsystem::HandleDamageTaken(const UTBDebugExamplesHealthComponent* InHealthComponent, float InDamage)
{
	// Playing with multiple clients in the editor runs several worlds at once, so skip the others.
	if (IsValid(InHealthComponent) && InHealthComponent->GetWorld() == GetWorld())
	{
		RecentDamage.Emplace(FPlatformTime::Seconds(), InDamage);
	}
}

double UTBDebugExamplesSubsystem::GetDamagePerSecond()
{
	const double OldestTime = FPlatformTime::Seconds() - 1.0;
	RecentDamage.RemoveAll([OldestTime] (const TPair<double, float>& Damage)
	{
		return Damage.Key < OldestTime;
	});
	
	double TotalDamage = 0.0;
	for (const TPair<double, float>& Damage : RecentDamage)
	{
		TotalDamage += Damage.Value;
	}
	
	return TotalDamage;
}
