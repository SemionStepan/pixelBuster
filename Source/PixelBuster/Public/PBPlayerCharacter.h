// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PBPlayerCharacter.generated.h"

UCLASS()
class PIXELBUSTER_API APBPlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APBPlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

private:
    void MoveForward(float Value);
    void MoveRight(float Value);
	void AttackLight();
	void AttackHeavy();

};
