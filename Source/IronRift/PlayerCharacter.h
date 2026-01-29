// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseCharacter.h"
#include "CharacterStates.h"
#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class AItem;
class UCharacterMovementComponent;
class UAnimMontage;

UCLASS()
class IRONRIFT_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	APlayerCharacter();
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override;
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

	void Attack();

	void SelectAttack();
	void AttackReset();

	UPROPERTY(BlueprintReadOnly)
	ECharacterState State = ECharacterState::ECS_Unequipped;
	UPROPERTY(BlueprintReadOnly)
	ECharacterAction Action = ECharacterAction::ECA_Unoccupied;
private:
	UPROPERTY(EditAnywhere)
	USpringArmComponent* SpringArm;
	UPROPERTY(EditAnywhere)
	UCameraComponent* Camera;
	UPROPERTY(VisibleInstanceOnly)
	AItem* OverlappingItem;
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	UPROPERTY(EditAnywhere)
	UAnimMontage* AttackMontage;
	float GroundSpeed;
	FName AttackSection = "1";
	FTimerHandle ResetCombo;
};
