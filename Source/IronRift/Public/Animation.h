// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "Animation.generated.h"

/**
 * 
 */
UCLASS()
class IRONRIFT_API UAnimation : public UAnimInstance
{
	GENERATED_BODY()
	
public:
	virtual void NativeInitializeAnimation() override;
	virtual void NativeUpdateAnimation(float DeltaTime) override;

	UPROPERTY(BlueprintReadOnly)
	class APlayerCharacter* Player;
	UPROPERTY(BlueprintReadOnly)
	class AOni* Oni;
	UPROPERTY(BlueprintReadOnly)
	class UCharacterMovementComponent* CharacterMovement;
	UPROPERTY(BlueprintReadOnly)
	float GroundSpeed;
	UPROPERTY(BlueprintReadOnly)
	bool IsFalling;
};
