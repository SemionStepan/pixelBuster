#include "PBEnemyCharacter.h"

#include "PBHealthComponent.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"

APBEnemyCharacter::APBEnemyCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    HealthComponent = CreateDefaultSubobject<UPBHealthComponent>(TEXT("HealthComponent"));

    GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
}

void APBEnemyCharacter::BeginPlay()
{
    Super::BeginPlay();

    PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
}

void APBEnemyCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!PlayerPawn || !HealthComponent || HealthComponent->IsDead())
    {
        return;
    }

    FVector Direction = PlayerPawn->GetActorLocation() - GetActorLocation();
    Direction.Z = 0.0f;

    if (!Direction.IsNearlyZero())
    {
        Direction.Normalize();
        AddMovementInput(Direction, 1.0f);
    }
}