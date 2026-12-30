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

    if (!PlayerPawn)
    {
        UE_LOG(LogTemp, Error, TEXT("ENEMY: PlayerPawn NOT FOUND"));
        return;
    }

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("ENEMY: Player found: %s, Class: %s"),
        *PlayerPawn->GetName(),
        *PlayerPawn->GetClass()->GetName()
    );

    UPBHealthComponent* PlayerHealth =
        PlayerPawn->FindComponentByClass<UPBHealthComponent>();

    if (PlayerHealth)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("ENEMY: Player HealthComponent FOUND. Health: %.1f / %.1f"),
            PlayerHealth->CurrentHealth,
            PlayerHealth->MaxHealth
        );
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("ENEMY: Player HealthComponent NOT FOUND"));
    }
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

    const float Distance = Direction.Size();

    if (Distance <= AttackRange)
    {
        const float CurrentTime = GetWorld()->GetTimeSeconds();

        if (CurrentTime >= NextAttackTime)
        {
            UPBHealthComponent* PlayerHealth =
                PlayerPawn->FindComponentByClass<UPBHealthComponent>();

            if (PlayerHealth && !PlayerHealth->IsDead())
            {
                UE_LOG(
                    LogTemp,
                    Warning,
                    TEXT("ENEMY ATTACK: Distance %.1f, Damage %.1f, Health before %.1f"),
                    Distance,
                    AttackDamage,
                    PlayerHealth->CurrentHealth
                );

                PlayerHealth->ApplyDamage(AttackDamage);

                UE_LOG(
                    LogTemp,
                    Warning,
                    TEXT("ENEMY ATTACK: Player health after %.1f"),
                    PlayerHealth->CurrentHealth
                );
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("ENEMY ATTACK: Player health component missing or player dead"));
            }

            NextAttackTime = CurrentTime + FMath::Max(AttackInterval, 0.01f);
        }

        return;
    }

    if (!Direction.IsNearlyZero())
    {
        Direction.Normalize();
        AddMovementInput(Direction, 1.0f);
    }
}