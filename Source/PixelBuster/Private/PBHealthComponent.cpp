
#include "PBHealthComponent.h"

UPBHealthComponent::UPBHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UPBHealthComponent::BeginPlay()
{
    Super::BeginPlay();

    MaxHealth = FMath::Max(0.0f, MaxHealth);
    CurrentHealth = MaxHealth;
    bIsDead = (CurrentHealth <= 0.0f);

    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

    if (bIsDead)
    {
        OnDeath.Broadcast();
    }
}

void UPBHealthComponent::ApplyDamage(float DamageAmount)
{
    if (bIsDead || DamageAmount <= 0.0f)
    {
        return;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth - DamageAmount,
        0.0f,
        MaxHealth
    );

    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);

    if (CurrentHealth <= 0.0f)
    {
        bIsDead = true;
        OnDeath.Broadcast();
    }
}

void UPBHealthComponent::Heal(float HealAmount)
{
    if (bIsDead || HealAmount <= 0.0f)
    {
        return;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth + HealAmount,
        0.0f,
        MaxHealth
    );

    OnHealthChanged.Broadcast(CurrentHealth, MaxHealth);
}

bool UPBHealthComponent::IsDead() const
{
    return bIsDead;
}
