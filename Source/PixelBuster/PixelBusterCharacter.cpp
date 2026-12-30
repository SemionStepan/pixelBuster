#include "PixelBusterCharacter.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"

APixelBusterCharacter::APixelBusterCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
    CameraBoom->SetupAttachment(RootComponent);
    CameraBoom->TargetArmLength = 800.0f;
    CameraBoom->SetRelativeRotation(FRotator(-60.0f, 0.0f, 0.0f));

    TopDownCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("TopDownCamera"));
    TopDownCameraComponent->SetupAttachment(CameraBoom);
}

void APixelBusterCharacter::BeginPlay()
{
    Super::BeginPlay();
}

void APixelBusterCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
}

void APixelBusterCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void APixelBusterCharacter::AttackLight()
{
    UE_LOG(LogTemp, Warning, TEXT("Light Attack!"));
}