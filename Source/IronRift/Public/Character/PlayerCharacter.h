// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "Character/CharacterStates.h"
#include "PlayerCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class AItem;
class UCharacterMovementComponent;
class UAnimMontage;
class UGroomComponent;
class ABaseWeapon;
class UHUDOverlay;

UCLASS()
class IRONRIFT_API APlayerCharacter : public ABaseCharacter
{
	GENERATED_BODY()
	
public:
	APlayerCharacter();
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override;
	virtual void BeginPlay() override;
	FORCEINLINE void SetOverlappingItem(AItem* Item) { OverlappingItem = Item; }
	FORCEINLINE ABaseWeapon* GetWeapon() { return EquippedWeapon; }
	bool IsAlive();

	/*
	* GetHit
	*/
	virtual void GetHit(const FVector& ImpactPoint) override;
	virtual FName CalculateHitDirection(const FVector& ImpactPoint);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
protected:
	virtual void PlayAnimation(const FName& Section, UAnimMontage* Montage);
	virtual void Die();
	virtual void Jump() override;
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
	bool IsMovingBack();

	void HeavyAttack();

	/*
	* SLIDE
	*/
	void TrySlide();
	bool CannotSlide();
	void StartSlide();
	UFUNCTION(BlueprintCallable)
	void FinishSlide();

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
	UFUNCTION(BlueprintCallable)
	void FinishStagger();

	/*
	* STATES
	*/
	UPROPERTY(BlueprintReadOnly)
	ECharacterState State = ECharacterState::ECS_Unequipped;
	UPROPERTY(BlueprintReadWrite)
	ECharacterAction Action = ECharacterAction::ECA_Unoccupied;
	UPROPERTY(BlueprintReadOnly)
	ECharacterAlive Alive = ECharacterAlive::ECA_Alive;
private:
	UHUDOverlay* Overlay;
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
	UPROPERTY(EditAnywhere)
	UAnimMontage* SlideMontage;
	UPROPERTY(EditAnywhere)
	UAnimMontage* HitReact;
	UPROPERTY(EditAnywhere)
	UAnimMontage* DieMontage;

	/*
	* CHARACTER
	*/
	UCharacterMovementComponent* Movement = GetCharacterMovement();
	float GroundSpeed;
	/*UPROPERTY(VisibleAnywhere)
	UGroomComponent* Hair;*/
	UPROPERTY(VisibleAnywhere)
	USkeletalMeshComponent* HairMesh;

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

	/*
	* SLIDE
	*/
	UPROPERTY(EditAnywhere)
	float SlideImpulse = 600.f;
	UPROPERTY(EditAnywhere)
	float SlideDuration = 0.8f;
	UPROPERTY(EditAnywhere)
	float SlideFriction = 0.1f;
	float DefaultFriction;
	float DefaultBraking;

	/*
	* Values
	*/
	float RunningCost = 5.f;
	float RunAttackCost = 30.f;
	float NormalAttackCost = 20.f;
	float HeavyCost = 50.f;

};
