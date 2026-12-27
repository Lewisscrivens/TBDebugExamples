// Copyright Lewis Scrivens. All Rights Reserved.

#pragma once

#include <Components/ActorComponent.h>

#include "TBDebugExamplesHealthComponent.generated.h"

class AActor;
class AController;
class UDamageType;

class UTBDebugExamplesHealthComponent;

DECLARE_MULTICAST_DELEGATE_TwoParams(FTBDebugExamplesDamageEvent, const UTBDebugExamplesHealthComponent* /* HealthComponent */, float /* Damage */);

/// @brief The current and maximum health of something.
/// @note The debug module registers a draw function for this type, so the debugger draws it as a bar.
USTRUCT(BlueprintType)
struct TBDEBUGEXAMPLES_API FTBDebugExamplesHealth
{
	GENERATED_BODY()
	
	/// @brief Get how much health is left, from zero to one.
	float GetPercent() const
	{
		return Max > 0.0f ? FMath::Clamp(Current / Max, 0.0f, 1.0f) : 0.0f;
	}
	
	/// Health that is left.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	float Current = 100.0f;
	
	/// Most health there can be, which is what healing goes back to.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	float Max = 100.0f;
};

/// @brief Gives an actor health, which goes down when the actor takes damage.
UCLASS(ClassGroup = (Examples), meta = (BlueprintSpawnableComponent))
class TBDEBUGEXAMPLES_API UTBDebugExamplesHealthComponent : public UActorComponent
{
	GENERATED_BODY()
	
public:
	
	UTBDebugExamplesHealthComponent();
	
	/// Begin UActorComponent Override
	virtual void BeginPlay() override;
	/// End UActorComponent Override
	
	/// @brief Set the health back to its maximum.
	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal();
	
	/// @brief Set the health to zero.
	UFUNCTION(BlueprintCallable, Category = "Health")
	void Kill();
	
	/// @brief Returns true if there is any health left, false otherwise.
	bool IsAlive() const;
	
	/// @brief Called when any health component in any world takes damage.
	static FTBDebugExamplesDamageEvent& OnAnyDamageTaken();
	
protected:
	
	/// @brief Called when the owning actor takes damage.
	UFUNCTION()
	void HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser);
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Health")
	FTBDebugExamplesHealth Health;
	
	static FTBDebugExamplesDamageEvent OnAnyDamageTakenEvent;
};
