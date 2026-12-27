// Copyright Lewis Scrivens. All Rights Reserved.

#include "TBDebugExamplesEnemy.h"

#include <Components/CapsuleComponent.h>
#include <Components/StaticMeshComponent.h>
#include <Engine/CollisionProfile.h>
#include <Engine/StaticMesh.h>
#include <Engine/World.h>
#include <EngineUtils.h>
#include <HAL/IConsoleManager.h>
#include <Kismet/GameplayStatics.h>
#include <Materials/MaterialInterface.h>
#include <UObject/ConstructorHelpers.h>

#include "TBDebugExamplesHealthComponent.h"

#if WITH_TB_DEBUG_DRAW
bool ATBDebugExamplesEnemy::bDrawSight = false;

static FAutoConsoleVariableRef CVarDrawEnemySight(
	TEXT("TB.DebugExamples.DrawEnemySight"),
	ATBDebugExamplesEnemy::bDrawSight,
	TEXT("Draw a line from each enemy to the player, which is red when the enemy sees them.")
);
#endif

ATBDebugExamplesEnemy::ATBDebugExamplesEnemy()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->InitCapsuleSize(40.0f, 90.0f);
	Capsule->SetCollisionProfileName(UCollisionProfile::Pawn_ProfileName);
	Capsule->SetNotifyRigidBodyCollision(true);
	SetRootComponent(Capsule);
	
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Capsule);
	Mesh->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	Mesh->SetRelativeScale3D(FVector(0.6, 0.6, 1.8));
	
	HealthComponent = CreateDefaultSubobject<UTBDebugExamplesHealthComponent>(TEXT("HealthComponent"));
	
	// Found in the constructor so that these are included when the project is packaged.
	static const ConstructorHelpers::FObjectFinder<UStaticMesh> MeshFinder(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (MeshFinder.Succeeded())
	{
		Mesh->SetStaticMesh(MeshFinder.Object);
	}
	
	static const ConstructorHelpers::FObjectFinder<UMaterialInterface> MaterialFinder(TEXT("/Game/Materials/MI_Grid_Red.MI_Grid_Red"));
	if (MaterialFinder.Succeeded())
	{
		Mesh->SetMaterial(0, MaterialFinder.Object);
	}
}

TArray<ATBDebugExamplesEnemy*> ATBDebugExamplesEnemy::GetEnemies(const UWorld* InWorld)
{
	if (!IsValid(InWorld))
	{
		return {};
	}
	
	TArray<ATBDebugExamplesEnemy*> Enemies;
	for (ATBDebugExamplesEnemy* const Enemy : TActorRange<ATBDebugExamplesEnemy>(InWorld))
	{
		Enemies.Add(Enemy);
	}
	
	return Enemies;
}

void ATBDebugExamplesEnemy::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	
	// Check this every frame, as the health can also be changed from the debugger.
	if (!HealthComponent->IsAlive())
	{
		Destroy();
		return;
	}
	
	const APawn* const PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	bSeesPlayer = CanSee(PlayerPawn);
	if (bSeesPlayer)
	{
		MoveTowards(PlayerPawn->GetActorLocation(), DeltaSeconds);
	}
	
	// This module is in Shipping builds, so wrap this to keep the debug code out of them.
#if WITH_TB_DEBUG_DRAW
	if (bDrawSight && IsValid(PlayerPawn))
	{
		FTBDebugDrawLibrary::DrawLine(GetWorld(), GetActorLocation(), PlayerPawn->GetActorLocation(), { .Color = bSeesPlayer ? FLinearColor::Red : FLinearColor::Gray });
	}
#endif
}

void ATBDebugExamplesEnemy::NotifyHit(UPrimitiveComponent* MyComp, AActor* Other, UPrimitiveComponent* OtherComp, bool bSelfMoved, FVector HitLocation, FVector HitNormal, FVector NormalImpulse, const FHitResult& Hit)
{
	Super::NotifyHit(MyComp, Other, OtherComp, bSelfMoved, HitLocation, HitNormal, NormalImpulse, Hit);
	
	if (!IsValid(OtherComp) || !OtherComp->IsSimulatingPhysics())
	{
		return;
	}
	
	// Use how much the hit slowed the object down, so that its mass doesn't matter.
	const float HitSpeed = static_cast<float>(NormalImpulse.Size()) / FMath::Max(OtherComp->GetMass(), 1.0f);
	if (HitSpeed >= MinHitSpeed)
	{
		UGameplayStatics::ApplyDamage(this, HitSpeed * DamagePerHitSpeed, nullptr, Other, nullptr);
	}
}

bool ATBDebugExamplesEnemy::SeesPlayer() const
{
	return bSeesPlayer;
}

UTBDebugExamplesHealthComponent* ATBDebugExamplesEnemy::GetHealthComponent() const
{
	return HealthComponent;
}

bool ATBDebugExamplesEnemy::CanSee(const AActor* InActor) const
{
	const UWorld* const CurrentWorld = GetWorld();
	if (!IsValid(CurrentWorld) || !IsValid(InActor) || GetDistanceTo(InActor) > SightRange)
	{
		return false;
	}
	
	FCollisionQueryParams QueryParams = FCollisionQueryParams();
	QueryParams.AddIgnoredActor(this);
	QueryParams.AddIgnoredActor(InActor);
	return !CurrentWorld->LineTraceTestByChannel(GetActorLocation(), InActor->GetActorLocation(), ECC_Visibility, QueryParams);
}

void ATBDebugExamplesEnemy::MoveTowards(const FVector& InLocation, float DeltaSeconds)
{
	const FVector ToLocation = (InLocation - GetActorLocation()) * FVector(1.0, 1.0, 0.0);
	const FVector Direction = ToLocation.GetSafeNormal();
	if (Direction.IsZero())
	{
		return;
	}
	
	SetActorRotation(Direction.Rotation());
	
	if (ToLocation.Size() > StopDistance)
	{
		AddActorWorldOffset(Direction * MoveSpeed * DeltaSeconds, true);
	}
}
