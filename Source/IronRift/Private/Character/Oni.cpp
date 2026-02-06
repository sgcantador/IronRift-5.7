// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Oni.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Animation/AnimInstance.h"
#include "HUD/HealthBarComponent.h"
#include "AttributeComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "NavigationPath.h"
#include "Navigation/PathFollowingComponent.h"

AOni::AOni()
{
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);

	HealthBarWidget = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
}

void AOni::BeginPlay()
{
	Super::BeginPlay();
	SpawnHealthBar(false);
	EnemyController = Cast<AAIController>(GetController());
	if (EnemyController && PatrolTarget)
	{
		FAIMoveRequest MoveRequest;
		MoveRequest.SetGoalActor(PatrolTarget);
		MoveRequest.SetAcceptanceRadius(15.f);
		FNavPathSharedPtr NavPath;
		EnemyController->MoveTo(MoveRequest, &NavPath);
		TArray<FNavPathPoint>& PathPoints = NavPath->GetPathPoints();
	}
}


void AOni::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	GroundSpeed = UKismetMathLibrary::VSizeXY(this->GetCharacterMovement()->Velocity);
	if (CombatTarget)
	{
		if (!InTargetRange(CombatTarget, CombatRadious))
		{
			CombatTarget = nullptr;
			if (HealthBarWidget)
			{
				SpawnHealthBar(false);
			}
		}
	}
	if (PatrolTarget)
	{
		if (InTargetRange(PatrolTarget, PatrolRadious))
		{
			PatrolTarget = ChoosePatrolTarget();
			MoveToTarget(PatrolTarget);
		}
	}
	GetWorldTimerManager().SetTimer(PatrolTimer, this, &AOni::PatrolTimerFinished, 5.f);
}

AActor* AOni::ChoosePatrolTarget()
{
	TArray<AActor*> ValidTargets;
	for (auto Target : PatrolTargets)
	{
		if (Target != PatrolTarget)
		{
			ValidTargets.AddUnique(Target);
		}
	}
	const int32 NumPatrolTargets = ValidTargets.Num();
	if (NumPatrolTargets > 0)
	{
		const int32 TargetSelection = FMath::RandRange(0, NumPatrolTargets - 1);
		return ValidTargets[TargetSelection];
	}
	return nullptr;
}

void AOni::GetHit(const FVector& ImpactPoint)
{
	Super::GetHit(ImpactPoint);
	SpawnHealthBar(true);
	if (Attributes && Attributes->IsAlive()) 
	{
		FName Section = CalculateHitDirection(ImpactPoint);
		UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
		if (AnimInstance && HitReact)
		{
			AnimInstance->Montage_Play(HitReact);
			AnimInstance->Montage_JumpToSection(Section, HitReact);
		}
	}
	else
	{
		Die();
	}
}

FName AOni::CalculateHitDirection(const FVector& ImpactPoint)
{
	const FVector Forward = GetActorForwardVector();
	const FVector ToHit = (ImpactPoint - GetActorLocation()).GetSafeNormal();
	const double CosTheta = FVector::DotProduct(Forward, ToHit);
	double Theta = FMath::Acos(CosTheta);
	Theta = FMath::RadiansToDegrees(Theta);
	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.f;
	}
	FName Section = TEXT("Back");
	if (Theta >= -45.f && Theta <= 45.f)
	{
		Section = TEXT("Front");
	}
	else if (Theta >= -135.f && Theta < -45.f)
	{
		Section = TEXT("Left");
	}
	else if (Theta >= 45.f && Theta < 135.f)
	{
		Section = TEXT("Right");
	}
	return Section;
}

float AOni::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (Attributes && HealthBarWidget)
	{
		Attributes->RecieveDamage(DamageAmount);
		HealthBarWidget->SetHealthPercent(Attributes->GetHealthPercent());
	}
	CombatTarget = EventInstigator->GetPawn();
	return DamageAmount;
}
void AOni::SpawnHealthBar(bool IsVisible)
{
	if (HealthBarWidget)
	{
		HealthBarWidget->SetVisibility(IsVisible);
	}
}

void AOni::Die()
{
	Super::Die();
	SpawnHealthBar(false);
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && DieAnimation)
	{
		AnimInstance->Montage_Play(DieAnimation);
		AnimInstance->Montage_JumpToSection(TEXT("Default"), DieAnimation);
	}
	Alive = ECharacterAlive::ECA_Dead;
}

bool AOni::InTargetRange(AActor* Target, double Radious)
{
	if (Target == nullptr) { return false; }
	const double DistanceToTarget = ((Target->GetActorLocation() - GetActorLocation()).Size());
	return DistanceToTarget <= Radious;
}

void AOni::MoveToTarget(AActor* Target)
{
	if (EnemyController == nullptr || Target == nullptr) { return; }
	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(Target);
	MoveRequest.SetAcceptanceRadius(15.f);
	EnemyController->MoveTo(MoveRequest);
}

void AOni::PatrolTimerFinished()
{
	MoveToTarget(PatrolTarget);
}
