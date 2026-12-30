#include "PBPlayerCharacter.h"

#include "PBHealthComponent.h"
#include "GameFramework/Controller.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/InputComponent.h"

APBPlayerCharacter::APBPlayerCharacter()
{
    GetCharacterMovement()->MaxWalkSpeed = 500.0f;

    HealthComponent = CreateDefaultSubobject<UPBHealthComponent>(TEXT("HealthComponent"));
}

void APBPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    PlayerInputComponent->BindAxis("MoveForward", this, &APBPlayerCharacter::MoveForward);
    PlayerInputComponent->BindAxis("MoveRight", this, &APBPlayerCharacter::MoveRight);
    PlayerInputComponent->BindAction("AttackLight", IE_Pressed, this, &APBPlayerCharacter::AttackLight);
    PlayerInputComponent->BindAction("AttackHeavy", IE_Pressed, this, &APBPlayerCharacter::AttackHeavy);
}

void APBPlayerCharacter::MoveForward(float Value)
{
    if (Controller && Value != 0.0f)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
        AddMovementInput(Direction, Value);
    }
}

void APBPlayerCharacter::MoveRight(float Value)
{
    if (Controller && Value != 0.0f)
    {
        const FRotator Rotation = Controller->GetControlRotation();
        const FRotator YawRotation(0.0f, Rotation.Yaw, 0.0f);

        const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
        AddMovementInput(Direction, Value);
    }
}

void APBPlayerCharacter::AttackLight()
{
    UE_LOG(LogTemp, Warning, TEXT("Light Attack!"));
}

void APBPlayerCharacter::AttackHeavy()
{
    UE_LOG(LogTemp, Warning, TEXT("Heavy Attack!"));
}