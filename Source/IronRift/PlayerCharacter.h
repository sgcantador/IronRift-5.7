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
class UGroomComponent;
class ABaseWeapon;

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
	/*
	* MOVEMENT
	*/
	void MoveForward(float Speed);
	void MoveRight(float Speed);
	void MouseX(float Speed);
	void MouseY(float Speed);

	void StartCrouch();
	void StopCrouch();

	void Sprint();
	void StopSprint();

	/*
	* ACTION
	*/
	void EKeyPressed();

	void EquipToHand(ABaseWeapon* OverlappingWeapon);
	void DrawWeapon();
	void SheathWeapon();

	void PlayDisarm(FName Arm);
	bool CanDisarm();
	bool CanArm();

	void Attack();
	bool CanAttack(UAnimInstance* AnimInstance);
	void SelectAttack();
	void AttackReset();

	/*
	* NOTIFY
	*/
	UFUNCTION(BlueprintCallable)
	void AttackEnd();
	UFUNCTION(BlueprintCallable)
	void Disarm();
	UFUNCTION(BlueprintCallable)
	void Arm();
	UFUNCTION(BlueprintCallable)
	void FinishDisarm();

	/*
	* STATES
	*/
	UPROPERTY(BlueprintReadOnly)
	ECharacterState State = ECharacterState::ECS_Unequipped;
	UPROPERTY(BlueprintReadWrite)
	ECharacterAction Action = ECharacterAction::ECA_Unoccupied;
private:
	/*
	* CAMERA
	*/
	UPROPERTY(EditAnywhere)
	USpringArmComponent* SpringArm;
	UPROPERTY(EditAnywhere)
	UCameraComponent* Camera;

	/*
	* MONTAGES
	*/
	UPROPERTY(EditAnywhere)
	UAnimMontage* AttackMontage;
	UPROPERTY(EditAnywhere)
	UAnimMontage* DisarmMontage;

	/*
	* CHARACTER
	*/
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	float GroundSpeed;
	UPROPERTY(VisibleAnywhere)
	UGroomComponent* Hair;

	/*
	* COMBAT
	*/
	FName AttackSection = "1";
	FTimerHandle ResetCombo;
	UPROPERTY(VisibleAnywhere)
	ABaseWeapon* EquippedWeapon;

	/*
	* OVERLAPS
	*/
	UPROPERTY(VisibleInstanceOnly)
	AItem* OverlappingItem;
};
