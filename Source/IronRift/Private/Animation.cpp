// Fill out your copyright notice in the Description page of Project Settings.


#include "Animation.h"
#include "Character/PlayerCharacter.h"
#include "Character/Oni.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/KismetMathLibrary.h"

void UAnimation::NativeInitializeAnimation()
{
	Super::NativeInitializeAnimation();

	Player = Cast<APlayerCharacter>(TryGetPawnOwner());
	if (Player)
	{
		CharacterMovement = Player->GetCharacterMovement();
	}
	Oni = Cast<AOni>(TryGetPawnOwner());
	if (Oni)
	{
		CharacterMovement = Oni->GetCharacterMovement();
	}
}

void UAnimation::NativeUpdateAnimation(float DeltaTime)
{
	Super::NativeUpdateAnimation(DeltaTime);
	if (Player)
	{
		IsFalling = CharacterMovement->IsFalling();
		GroundSpeed = UKismetMathLibrary::VSizeXY(CharacterMovement->Velocity);
	}
	if (Oni)
	{
		GroundSpeed = UKismetMathLibrary::VSizeXY(CharacterMovement->Velocity);
	}
}
