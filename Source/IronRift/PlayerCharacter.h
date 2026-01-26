// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class AItem;
class UCharacterMovementComponent;

UCLASS()
class IRONRIFT_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	APlayerCharacter();
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	FORCEINLINE void SetOverlappingItem(AItem* Item) { OverlappingItem = Item; }
protected:
	void MoveForward(float Speed);
	void MoveRight(float Speed);
	void MouseX(float Speed);
	void MouseY(float Speed);

	void StartCrouch();
	void StopCrouch();

	void Sprint();
	void StopSprint();

	void EKeyPressed();

private:
	UPROPERTY(EditAnywhere)
	USpringArmComponent* SpringArm;
	UPROPERTY(EditAnywhere)
	UCameraComponent* Camera;
	UPROPERTY(VisibleInstanceOnly)
	AItem* OverlappingItem;
	UCharacterMovementComponent* Movement = GetCharacterMovement();

};
