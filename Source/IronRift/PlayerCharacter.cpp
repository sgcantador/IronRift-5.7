// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h" 
#include "BaseWeapon.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);


	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

}

void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAxis(TEXT("MoveForward"), this, &APlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis(TEXT("MoveRight"), this, &APlayerCharacter::MoveRight);

	PlayerInputComponent->BindAxis(TEXT("CameraX"), this, &APlayerCharacter::MouseX);
	PlayerInputComponent->BindAxis(TEXT("CameraY"), this, &APlayerCharacter::MouseY);

	PlayerInputComponent->BindAction(TEXT("Jump"), EInputEvent::IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAction(TEXT("Interact"), EInputEvent::IE_Pressed, this, &APlayerCharacter::EKeyPressed);
	PlayerInputComponent->BindAction(TEXT("Sprint"), EInputEvent::IE_Pressed, this, &APlayerCharacter::Sprint);
	PlayerInputComponent->BindAction(TEXT("Crouch"), EInputEvent::IE_Pressed, this, &APlayerCharacter::Crouch);
	PlayerInputComponent->BindAction(TEXT("Crouch"), EInputEvent::IE_Released, this, &APlayerCharacter::UnCrouch);
	PlayerInputComponent->BindAction(TEXT("Sprint"), EInputEvent::IE_Released, this, &APlayerCharacter::StopSprint);
}

void APlayerCharacter::MoveForward(float Speed)
{
	if (Controller && (Speed != 0.f))
	{
		const FRotator ControlRotation = GetControlRotation();
		const FRotator YawRotation(0.f, ControlRotation.Yaw, 0.f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
		AddMovementInput(Direction, Speed);
	}
}

void APlayerCharacter::MoveRight(float Speed)
{
	if (Controller && (Speed != 0.f))
	{
		const FRotator ControlRotation = GetControlRotation();
		const FRotator YawRotation(0.f,ControlRotation.Yaw,0.f);
		const FVector Direction = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);
		AddMovementInput(Direction, Speed);
	}
}

void APlayerCharacter::MouseX(float Speed)
{
	if (Controller && (Speed != 0.f))
	{
		AddControllerYawInput(Speed);
	}
}

void APlayerCharacter::MouseY(float Speed)
{
	if (Controller && (Speed != 0.f))
	{
		AddControllerPitchInput(Speed);
	}
}

void APlayerCharacter::Crouch()
{
	UCapsuleComponent* Capsule = GetCapsuleComponent();
	if (Capsule)
	{
		Capsule->SetCapsuleHalfHeight(50.f);
	}
}

void APlayerCharacter::UnCrouch()
{
	UCapsuleComponent* Capsule = GetCapsuleComponent();
	if (Capsule)
	{
		Capsule->SetCapsuleHalfHeight(92.f);
	}
}

void APlayerCharacter::Sprint()
{
	Movement = GetCharacterMovement();
	if (Movement)
	{
		Movement->MaxWalkSpeed = 600.f;
	}
}

void APlayerCharacter::StopSprint()
{
	Movement = GetCharacterMovement();
	if (Movement)
	{
		Movement->MaxWalkSpeed = 350.f;
	}
}

void APlayerCharacter::EKeyPressed()
{
	ABaseWeapon* OverlappingWeapon = Cast<ABaseWeapon>(OverlappingItem);
	if (OverlappingWeapon)
	{
		OverlappingWeapon->Equip(GetMesh(), TEXT("RightHandSocket"));
	}
}
