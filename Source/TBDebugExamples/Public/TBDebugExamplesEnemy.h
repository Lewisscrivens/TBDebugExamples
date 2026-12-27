// Copyright Lewis Scrivens. All Rights Reserved.

#pragma once

#include <GameFramework/Pawn.h>

#include <Library/TBDebugDrawLibrary.h>

#include "TBDebugExamplesEnemy.generated.h"

class UCapsuleComponent;
class UStaticMeshComponent;

class UTBDebugExamplesHealthComponent;

/// @brief Simple enemy that moves towards the player when it can see them, and is hurt by physics objects that hit it.
/// @note This isn't replicated, as it's only here to have something to debug.
UCLASS()
class TBDEBUGEXAMPLES_API ATBDebugExamplesEnemy : public APawn
{
	GENERATED_BODY()
	
public:
	
	ATBDebugExamplesEnemy();
	
	/// @brief Get every enemy in a world.
	static TArray<ATBDebugExamplesEnemy*> GetEnemies(const UWorld* InWorld);
	
	/// Begin AActor Override
	virtual void Tick(float DeltaSeconds) override;
	virtual void NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit) override;
	/// End AActor Override
	
	/// @brief Returns true if the enemy can see the player, false otherwise.
	bool SeesPlayer() const;
	
	/// @brief Get the component that holds the enemy's health.
	UTBDebugExamplesHealthComponent* GetHealthComponent() const;
	
#if WITH_TB_DEBUG_DRAW
	/// Draw a line from each enemy to the player, which is red when the enemy sees them.
	static bool bDrawSight;
#endif
	
protected:
	
	/// @brief Returns true if an actor is in range with nothing in the way, false otherwise.
	bool CanSee(const AActor* InActor) const;
	
	/// @brief Turn to face a location and move towards it, stopping when close.
	void MoveTowards(const FVector& InLocation, float DeltaSeconds);
	
	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<UCapsuleComponent> Capsule = nullptr;
	
	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<UStaticMeshComponent> Mesh = nullptr;
	
	UPROPERTY(VisibleAnywhere, Category = "Enemy")
	TObjectPtr<UTBDebugExamplesHealthComponent> HealthComponent = nullptr;
	
	/// How far away the player can be seen from.
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float SightRange = 2000.0f;
	
	/// Speed the enemy moves at in cm/s.
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float MoveSpeed = 200.0f;
	
	/// How close the enemy gets to the player.
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float StopDistance = 250.0f;
	
	/// Physics objects that hit slower than this do no damage.
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float MinHitSpeed = 200.0f;
	
	/// Damage done for each cm/s a physics object hits at.
	UPROPERTY(EditAnywhere, Category = "Enemy")
	float DamagePerHitSpeed = 0.03f;
	
	/// Can the enemy see the player?
	UPROPERTY(VisibleInstanceOnly, Transient, Category = "Enemy")
	bool bSeesPlayer = false;
};
