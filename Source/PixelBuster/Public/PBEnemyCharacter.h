#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PBEnemyCharacter.generated.h"

class UPBHealthComponent;

UCLASS()
class PIXELBUSTER_API APBEnemyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APBEnemyCharacter();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
    TObjectPtr<UPBHealthComponent> HealthComponent;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
    float ChaseSpeed = 250.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    float AttackRange = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    float AttackDamage = 10.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    float AttackInterval = 1.0f;

private:
    APawn* PlayerPawn = nullptr;
    float NextAttackTime = 0.0f;
};