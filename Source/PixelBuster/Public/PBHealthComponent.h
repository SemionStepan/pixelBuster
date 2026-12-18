#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PBHealthComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(
    FPBHealthChanged,
    float, CurrentHealth,
    float, MaxHealth
);

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FPBOnDeath);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PIXELBUSTER_API UPBHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UPBHealthComponent();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Health")
    float MaxHealth = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category="Health")
    float CurrentHealth = 100.0f;

    UPROPERTY(BlueprintReadOnly, Category="Health")
    bool bIsDead = false;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FPBHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FPBOnDeath OnDeath;

    UFUNCTION(BlueprintCallable, Category="Health")
    void ApplyDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category="Health")
    void Heal(float HealAmount);

    UFUNCTION(BlueprintPure, Category="Health")
    bool IsDead() const;
};
