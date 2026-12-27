// Copyright Lewis Scrivens. All Rights Reserved.

#include "TBDebugExamplesHealthComponent.h"

#include <GameFramework/Actor.h>

FTBDebugExamplesDamageEvent UTBDebugExamplesHealthComponent::OnAnyDamageTakenEvent;

UTBDebugExamplesHealthComponent::UTBDebugExamplesHealthComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UTBDebugExamplesHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	
	AActor* const OwningActor = GetOwner();
	if (IsValid(OwningActor))
	{
		OwningActor->OnTakeAnyDamage.AddDynamic(this, &ThisClass::HandleTakeAnyDamage);
	}
}

void UTBDebugExamplesHealthComponent::Heal()
{
	Health.Current = Health.Max;
}

void UTBDebugExamplesHealthComponent::Kill()
{
	Health.Current = 0.0f;
}

bool UTBDebugExamplesHealthComponent::IsAlive() const
{
	return Health.Current > 0.0f;
}

FTBDebugExamplesDamageEvent& UTBDebugExamplesHealthComponent::OnAnyDamageTaken()
{
	return OnAnyDamageTakenEvent;
}

void UTBDebugExamplesHealthComponent::HandleTakeAnyDamage(AActor* DamagedActor, float Damage, const UDamageType* DamageType, AController* InstigatedBy, AActor* DamageCauser)
{
	const float DamageTaken = FMath::Min(Damage, Health.Current);
	if (DamageTaken <= 0.0f)
	{
		return;
	}
	
	Health.Current -= DamageTaken;
	OnAnyDamageTakenEvent.Broadcast(this, DamageTaken);
}
