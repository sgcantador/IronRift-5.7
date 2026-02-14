// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/PlayerCharacter.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/CapsuleComponent.h" 
#include "Components/BoxComponent.h"
#include "AttributeComponent.h"
#include "Animation/AnimMontage.h"
#include "Kismet/KismetMathLibrary.h"
#include "Animation/AnimInstance.h"
#include "BaseWeapon.h"
#include "GroomComponent.h"
#include "HUD/MainHUD.h"
#include "HUD/HUDOverlay.h"

APlayerCharacter::APlayerCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	GetCharacterMovement()->GetNavAgentPropertiesRef().bCanCrouch = true;

	AutoPossessPlayer = EAutoReceiveInput::Player0;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(GetRootComponent());
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	HairMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("HairMesh"));
	HairMesh->SetupAttachment(GetMesh(), TEXT("head"));
	/*Hair = CreateDefaultSubobject<UGroomComponent>(TEXT("Hair"));
	Hair->SetupAttachment(GetMesh());
	Hair->AttachmentName = FString("head");*/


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
	PlayerInputComponent->BindAction(TEXT("HeavyAttack"), EInputEvent::IE_Pressed, this, &APlayerCharacter::HeavyAttack);
}

void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	GroundSpeed = UKismetMathLibrary::VSizeXY(this->GetCharacterMovement()->Velocity);

	if (Overlay && Attributes)
	{
		Overlay->SetStaminaPercent(Attributes->GetStaminaPercent());
		Attributes->RegenerateStamina(10.f * DeltaTime);
	}
}

void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	DefaultFriction = Movement->GroundFriction;
	DefaultBraking = Movement->BrakingFrictionFactor;
	Tags.Add(TEXT("Player"));

	APlayerController* PlayerController = Cast<APlayerController>(GetController());
	if (PlayerController)
	{
		AMainHUD* HUD = Cast<AMainHUD>(PlayerController->GetHUD());
		if (HUD)
		{
			Overlay = HUD->GetOverlay();
			if (Overlay && Attributes)
			{
				Overlay->SetHealthPercent(Attributes->GetHealthPercent());
				Overlay->SetStaminaPercent(Attributes->GetStaminaPercent());
			}
		}
	}
}

bool APlayerCharacter::IsAlive()
{
	return Alive == ECharacterAlive::ECA_Alive;
}

void APlayerCharacter::GetHit(const FVector& ImpactPoint)
{
	Super::GetHit(ImpactPoint);

	if(Attributes && Attributes->IsAlive())
	{
		FName Section = CalculateHitDirection(ImpactPoint);
		Action = ECharacterAction::ECA_Stagger;
		PlayAnimation(Section, HitReact); 
	}
	else
	{
		Die();
	}
	
}

FName APlayerCharacter::CalculateHitDirection(const FVector& ImpactPoint)
{
	return Super::CalculateHitDirection(ImpactPoint);
}

float APlayerCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
	if (Overlay && Attributes)
	{
		Overlay->SetHealthPercent(Attributes->GetHealthPercent());
	}
	
	return DamageAmount;
}

void APlayerCharacter::PlayAnimation(const FName& Section, UAnimMontage* Montage)
{
	Super::PlayAnimation(Section, Montage);
}

void APlayerCharacter::Die()
{
	Super::Die();

	SetLifeSpan(2.f);
	EquippedWeapon->PlayerDeath();

	if(DieMontage)
	{ 
		PlayAnimation(TEXT("Default"), DieMontage);
	}
	

	Alive = ECharacterAlive::ECA_Dead;
}

void APlayerCharacter::Jump()
{
	if (Alive != ECharacterAlive::ECA_Alive) { return; }
	Super::Jump();
}

void APlayerCharacter::MoveForward(float Speed)
{
	if (Action != ECharacterAction::ECA_Unoccupied || Alive == ECharacterAlive::ECA_Dead) { return; }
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
	if (Action != ECharacterAction::ECA_Unoccupied || Alive == ECharacterAlive::ECA_Dead){ return; }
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
	if (Action != ECharacterAction::ECA_Unoccupied || Alive == ECharacterAlive::ECA_Dead) { return; }
	if (GroundSpeed > 400)
	{
		TrySlide();
	}
	else
	{
		Crouch();
	}
}

void APlayerCharacter::StopCrouch()
{
	UnCrouch();
}

void APlayerCharacter::Sprint()
{
	if (Attributes)
	{
		if (Attributes->GetStamina() < RunningCost) { return; }
		Attributes->ConsumeStamina(RunningCost);
	}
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
	OverlappingWeapon->SetOwner(this);
	OverlappingItem = nullptr;
	State = ECharacterState::ECS_Equipped;
	OverlappingWeapon->SetOwner(this);
	OverlappingWeapon->SetInstigator(this);
}

void APlayerCharacter::DrawWeapon()
{
	if (Alive == ECharacterAlive::ECA_Dead) { return; }
	PlayDisarm(FName("Draw"));
	Action = ECharacterAction::ECA_Equipping;
	State = ECharacterState::ECS_Equipped;
}

void APlayerCharacter::SheathWeapon()
{
	if (Alive == ECharacterAlive::ECA_Dead) { return; }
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
			if (Attributes)
			{
				if (Attributes->GetStamina() < RunAttackCost) { return; }
				Attributes->ConsumeStamina(RunAttackCost);
			}
			AnimInstance->Montage_JumpToSection(TEXT("Running"), AttackMontage);

		}
		else if (IsMovingBack())
		{
			if (Attributes)
			{
				if (Attributes->GetStamina() < NormalAttackCost) { return; }
				Attributes->ConsumeStamina(NormalAttackCost);
			}
			AnimInstance->Montage_JumpToSection(TEXT("Backing"), AttackMontage);
		}
		else if (Action == ECharacterAction::ECA_Sliding)
		{
			if (Attributes)
			{
				if (Attributes->GetStamina() < RunAttackCost) { return; }
				Attributes->ConsumeStamina(RunAttackCost);
			}
			AnimInstance->Montage_JumpToSection(TEXT("Slide"), AttackMontage);
		}
		else
		{
			if (Attributes)
			{
				if (Attributes->GetStamina() < NormalAttackCost) { return; }
				Attributes->ConsumeStamina(NormalAttackCost);
			}
			GetWorldTimerManager().ClearTimer(ResetCombo);
			GetWorldTimerManager().SetTimer(ResetCombo, this, &APlayerCharacter::AttackReset, 2.f);
			AnimInstance->Montage_JumpToSection(AttackSection, AttackMontage);
			SelectAttack();
		}
			Action = ECharacterAction::ECA_Attacking;
	}
}

bool APlayerCharacter::CanAttack(UAnimInstance* AnimInstance)
{
	return State == ECharacterState::ECS_Equipped && AnimInstance && AttackMontage && Action == ECharacterAction::ECA_Unoccupied && Alive == ECharacterAlive::ECA_Alive;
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

bool APlayerCharacter::IsMovingBack()
{
	FVector Velocity = GetVelocity();
	Velocity.Z = 0.f;

	if (Velocity.IsNearlyZero()) { return false; }

	FVector Forward = GetActorForwardVector();

	float Dot = FVector::DotProduct(Forward.GetSafeNormal(), Velocity.GetSafeNormal());

	return Dot < -0.3f;
}

void APlayerCharacter::HeavyAttack()
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (CanAttack(AnimInstance))
	{
		if (Attributes)
		{
			if (Attributes->GetStamina() < HeavyCost) { return; }
			Attributes->ConsumeStamina(HeavyCost);
		}
		AnimInstance->Montage_Play(AttackMontage);
		AnimInstance->Montage_JumpToSection(TEXT("Charged"), AttackMontage);
		Action = ECharacterAction::ECA_Attacking;
	}
}

void APlayerCharacter::TrySlide()
{
	if (CannotSlide()) { return; }
	StartSlide();
}

bool APlayerCharacter::CannotSlide()
{
	return Action == ECharacterAction::ECA_Sliding || GroundSpeed < 360 || !Movement->IsMovingOnGround() || Alive == ECharacterAlive::ECA_Dead;
}

void APlayerCharacter::StartSlide()
{
	Action = ECharacterAction::ECA_Sliding;

	Crouch();

	Movement->GroundFriction = SlideFriction;
	Movement->BrakingFrictionFactor = 0.f;


	FVector SlideDir = GetActorForwardVector();
	LaunchCharacter(SlideDir * SlideImpulse, true, true);
	PlayAnimMontage(SlideMontage);
}

void APlayerCharacter::FinishSlide()
{
	Action = ECharacterAction::ECA_Unoccupied;
	Movement->GroundFriction = DefaultFriction;
	Movement->BrakingFrictionFactor = DefaultBraking;
	UnCrouch();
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

void APlayerCharacter::FinishStagger()
{
	Action = ECharacterAction::ECA_Unoccupied;
}
