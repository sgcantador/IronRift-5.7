// Fill out your copyright notice in the Description page of Project Settings.


#include "PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h" 
#include "Animation/AnimMontage.h"
#include "Kismet/KismetMathLibrary.h"
#include "Animation/AnimInstance.h"
#include "BaseWeapon.h"
#include "GroomComponent.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	Hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	Hair->AttachmentName = FString("head");


	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->SetCrouchedHalfHeight(60.f);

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
	PlayerInputComponent->BindAction(TEXT("Crouch"), EInputEvent::IE_Pressed, this, &APlayerCharacter::StartCrouch);
	PlayerInputComponent->BindAction(TEXT("Crouch"), EInputEvent::IE_Released, this, &APlayerCharacter::StopCrouch);
	PlayerInputComponent->BindAction(TEXT("Sprint"), EInputEvent::IE_Released, this, &APlayerCharacter::StopSprint);
	PlayerInputComponent->BindAction(TEXT("Attack"), EInputEvent::IE_Pressed, this, &APlayerCharacter::Attack);
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	GroundSpeed = UKismetMathLibrary::VSizeXY(this->GetCharacterMovement()->Velocity);

	GetWorldTimerManager().SetTimer(ResetCombo, this, &APlayerCharacter::AttackReset, 1.f);
}

void APlayerCharacter::MoveForward(float Speed)
{
	if (Action != ECharacterAction::ECA_Unoccupied) { return; }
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
	if (Action != ECharacterAction::ECA_Unoccupied) { return; }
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

void APlayerCharacter::StartCrouch()
{
	if (Action != ECharacterAction::ECA_Unoccupied) { return; }
	Crouch();
}

void APlayerCharacter::StopCrouch()
{
	UnCrouch();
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
	if (OverlappingWeapon && State == ECharacterState::ECS_Unequipped)
	{
		EquipToHand(OverlappingWeapon);
	}
	else
	{

		if (CanDisarm())
		{
			SheathWeapon();
		}
		if (CanArm())
		{
			DrawWeapon();
		}
	}
}

void APlayerCharacter::EquipToHand(ABaseWeapon* OverlappingWeapon)
{
	OverlappingWeapon->Equip(GetMesh(), TEXT("RightHandSocket"));
	EquippedWeapon = OverlappingWeapon;
	OverlappingItem = nullptr;
	State = ECharacterState::ECS_Equipped;
}

void APlayerCharacter::DrawWeapon()
{
	PlayDisarm(FName("Draw"));
	Action = ECharacterAction::ECA_Equipping;
	State = ECharacterState::ECS_Equipped;
}

void APlayerCharacter::SheathWeapon()
{
	PlayDisarm(FName("Sheath"));
	Action = ECharacterAction::ECA_Equipping;
	State = ECharacterState::ECS_Unequipped;
}

void APlayerCharacter::PlayDisarm(FName Arm)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && DisarmMontage)
	{
		AnimInstance->Montage_Play(DisarmMontage);
		AnimInstance->Montage_JumpToSection(Arm, DisarmMontage);
	}
}

bool APlayerCharacter::CanDisarm()
{
	return Action == ECharacterAction::ECA_Unoccupied && EquippedWeapon != nullptr && State == ECharacterState::ECS_Equipped;
}

bool APlayerCharacter::CanArm()
{
	return Action == ECharacterAction::ECA_Unoccupied && EquippedWeapon != nullptr && State == ECharacterState::ECS_Unequipped;
}

void APlayerCharacter::Attack()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (CanAttack(AnimInstance))
	{
		AnimInstance->Montage_Play(AttackMontage);
		if (GroundSpeed > 400) 
		{
			AnimInstance->Montage_JumpToSection(TEXT("Running"), AttackMontage);
		}
		else
		{
			AnimInstance->Montage_JumpToSection(AttackSection, AttackMontage);
			SelectAttack();
		}
			Action = ECharacterAction::ECA_Attacking;
	}
}

bool APlayerCharacter::CanAttack(UAnimInstance* AnimInstance)
{
	return State == ECharacterState::ECS_Equipped && AnimInstance && AttackMontage && Action == ECharacterAction::ECA_Unoccupied;
}

void APlayerCharacter::SelectAttack()
{
	if (AttackSection == "1")
	{
		AttackSection = "2";
	}
	else if (AttackSection == "2")
	{
		AttackSection = "3";
	}
	else if (AttackSection == "3")
	{
		AttackSection = "1";
	}
}

void APlayerCharacter::AttackReset()
{
	AttackSection = "1";
}

void APlayerCharacter::AttackEnd()
{
	Action = ECharacterAction::ECA_Unoccupied;
}

void APlayerCharacter::Disarm()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("pelvisSocket"));
	}
}

void APlayerCharacter::Arm()
{
	if (EquippedWeapon)
	{
		EquippedWeapon->AttachMeshToSocket(GetMesh(), FName("RightHandSocket"));
	}
}

void APlayerCharacter::FinishDisarm()
{
	Action = ECharacterAction::ECA_Unoccupied;
}