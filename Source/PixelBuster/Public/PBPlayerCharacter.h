#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PBPlayerCharacter.generated.h"

class UPBHealthComponent;

UCLASS()
class PIXELBUSTER_API APBPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    APBPlayerCharacter();

protected:
    virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

public:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
    TObjectPtr<UPBHealthComponent> HealthComponent;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
    void AttackLight();
    void AttackHeavy();
};