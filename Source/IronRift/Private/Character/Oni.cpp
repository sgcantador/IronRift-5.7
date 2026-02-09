// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Oni.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Kismet/GameplayStatics.h"
#include "Animation/AnimInstance.h"
#include "HUD/HealthBarComponent.h"
#include "AttributeComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "AIController.h"
#include "NavigationPath.h"
#include "Navigation/PathFollowingComponent.h"
#include "Perception/PawnSensingComponent.h"

AOni::AOni()
{
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);

	HealthBarWidget = CreateDefaultSubobject<UHealthBarComponent>(TEXT("HealthBar"));
	HealthBarWidget->SetupAttachment(GetRootComponent());

	PawnSensing = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));

	HitBox = CreateDefaultSubobject<UBoxComponent>(TEXT("HitBox"));
	HitBox->SetupAttachment(GetMesh());
	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("StartPoint"));
	BoxTraceStart->SetupAttachment(GetRootComponent());
	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("EndPoint"));
	BoxTraceEnd->SetupAttachment(GetRootComponent());

	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;
	bUseControllerRotationPitch = false;
	bUseControllerRotationRoll = false;
}

void AOni::BeginPlay()
{
	Super::BeginPlay();

	SpawnHealthBar(false);
	Tags.Add(TEXT("Enemy"));

	EnemyController = Cast<AAIController>(GetController());
	MoveToTarget(PatrolTarget);

	//Bind the delegate so PawnSeen works
	if (PawnSensing)
	{
		PawnSensing->OnSeePawn.AddDynamic(this, &AOni::PawnSeen);
	}
	HitBox->OnComponentBeginOverlap.AddDynamic(this, &AOni::OnBoxOverlap);
}

void AOni::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if(State > EEnemyState::EES_Patrolling && Alive != ECharacterAlive::ECA_Dead)
	{
		CheckCombatTarget();
	}
	else
	{
		CheckPatrolTarget();
	}
}

void AOni::GetHit(const FVector& ImpactPoint)
{
	Super::GetHit(ImpactPoint);

	SpawnHealthBar(true);
	if (Attributes && Attributes->IsAlive())
	{
		FName Section = CalculateHitDirection(ImpactPoint);
		PlayAnimation(Section, HitReact);
	}
	else
	{
		Die();
	}
}

FName AOni::CalculateHitDirection(const FVector& ImpactPoint)
{
	return Super::CalculateHitDirection(ImpactPoint);
}
float AOni::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (HealthBarWidget)
	{
		//Update HealthBar
		HealthBarWidget->SetHealthPercent(Attributes->GetHealthPercent());
	}
	//Set target to whoever hit it and start chase
	CombatTarget = EventInstigator->GetPawn();
	StartChasing();
	return DamageAmount;
}

void AOni::CheckPatrolTarget()

{
	if (PatrolTarget)
	{
		if (InTargetRange(PatrolTarget, PatrolRadious))
		{
			PatrolTarget = ChoosePatrolTarget();
			GetWorldTimerManager().SetTimer(PatrolTimer, this, &AOni::PatrolTimerFinished, 5.f);
		}
	}
}

void AOni::LoseInterest()
{
	SpawnHealthBar(false);
	CombatTarget = nullptr;
}

void AOni::StartPatrolling()
{
	State = EEnemyState::EES_Patrolling;
	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
	MoveToTarget(PatrolTarget);
}

AActor* AOni::ChoosePatrolTarget()
{
	//Create an array with all Targets but the last they went so it doesnt repeat
	TArray<AActor*> ValidTargets;
	for (auto Target : PatrolTargets)
	{
		if (Target != PatrolTarget)
		{
			ValidTargets.AddUnique(Target);
		}
	}
	//Select random target from the ValidTargets
	const int32 NumPatrolTargets = ValidTargets.Num();
	if (NumPatrolTargets > 0)
	{
		const int32 TargetSelection = FMath::RandRange(0, NumPatrolTargets - 1);
		return ValidTargets[TargetSelection];
	}
	return nullptr;
}

void AOni::PawnSeen(APawn* SeenPawn)
{
	const bool bShouldChaseTarget =
		Alive != ECharacterAlive::ECA_Dead &&
		State != EEnemyState::EES_Chasing &&
		State < EEnemyState::EES_Attacking &&
		SeenPawn->ActorHasTag(TEXT("Player"));

	if (bShouldChaseTarget)
	{
		CombatTarget = SeenPawn;
		ClearPatrolTimer();
		StartChasing();
	}
}

void AOni::CheckCombatTarget()
{
	if (IsOutsideCombatRadious())
	{
		ClearAttackTimer();
		LoseInterest();
		StartPatrolling();
	}
	else if (IsOutsideAttackRadious() && State != EEnemyState::EES_Chasing)
	{
		StartChasing();
	}
	else if (IsInsideAttackRadious() && State != EEnemyState::EES_Attacking)
	{
		if (CanAttack())
		{
			StartAttackTimer();
		}
	}
}

void AOni::StartChasing()
{
	State = EEnemyState::EES_Chasing;
	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
	MoveToTarget(CombatTarget);
}

void AOni::Attack()
{
	PlayAnimation(TEXT("Default"), AttackMontage);
	State = EEnemyState::EES_Engaged;
}

void AOni::OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (this->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy"))) { return; }
	const FVector Start = BoxTraceStart->GetComponentLocation();
	const FVector End = BoxTraceEnd->GetComponentLocation();

	TArray<AActor*> ActorsToIgnore;
	for (AActor* Actor : IgnoreActors)
	{
		ActorsToIgnore.AddUnique(Actor);
	}
	ActorsToIgnore.Add(this);
	TArray<FHitResult> BoxHit;
	UKismetSystemLibrary::BoxTraceMulti(
		this,
		Start,
		End,
		FVector(30.f, 30.f, 30.f),
		BoxTraceStart->GetComponentRotation(),
		ETraceTypeQuery::TraceTypeQuery1,
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		BoxHit,
		true
	);
	for (const FHitResult& Hit : BoxHit)
	{
		if (this->ActorHasTag(TEXT("Enemy")) && OtherActor->ActorHasTag(TEXT("Enemy"))) { return; }
		AActor* HitActor = Hit.GetActor();
		if (!HitActor) continue;

		if (IgnoreActors.Contains(HitActor)) continue;

		// Damage
		UGameplayStatics::ApplyDamage(
			HitActor,
			Damage,
			GetInstigator()->GetController(),
			this,
			UDamageType::StaticClass()
		);
		if (IHitInterface* HitInterface = Cast<IHitInterface>(HitActor))
		{
			HitInterface->GetHit(Hit.ImpactPoint);
		}

		IgnoreActors.AddUnique(HitActor);
	}
}

void AOni::StartAttackTimer()
{
	State = EEnemyState::EES_Attacking;
	const float AttackTime = FMath::RandRange(AttackMin, AttackMax);
	GetWorldTimerManager().SetTimer(AttackTimer, this, &AOni::Attack, AttackTime);
}

void AOni::ClearAttackTimer()
{
	GetWorldTimerManager().ClearTimer(AttackTimer);
}

void AOni::ClearPatrolTimer()
{
	GetWorldTimerManager().ClearTimer(PatrolTimer);
}

void AOni::PatrolTimerFinished()
{
	MoveToTarget(PatrolTarget);
}

bool AOni::IsInsideAttackRadious()
{
	return InTargetRange(CombatTarget, AttackRadious);
}

bool AOni::IsOutsideAttackRadious()
{
	return !InTargetRange(CombatTarget, AttackRadious);
}

bool AOni::IsOutsideCombatRadious()
{
	return !InTargetRange(CombatTarget, CombatRadious);
}

bool AOni::InTargetRange(AActor* Target, double Radious)
{
	//If there isnt a target return
	if (Target == nullptr) { return false; }
	//Calculate distance to the target and if it is smaller than the radious go there
	const double DistanceToTarget = ((Target->GetActorLocation() - GetActorLocation()).Size());
	return DistanceToTarget <= Radious;
}

bool AOni::CanAttack()
{
	return IsInsideAttackRadious() && Alive != ECharacterAlive::ECA_Dead && State != EEnemyState::EES_Engaged;
}

void AOni::MoveToTarget(AActor* Target)
{
	if (EnemyController == nullptr || Target == nullptr) { return; }
	FAIMoveRequest MoveRequest;
	MoveRequest.SetGoalActor(Target);
	MoveRequest.SetAcceptanceRadius(15.f);
	EnemyController->MoveTo(MoveRequest);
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
	PlayAnimation(TEXT("Default"), DieAnimation);
	Alive = ECharacterAlive::ECA_Dead;
}

void AOni::PlayAnimation(const FName& Section, UAnimMontage* Montage)
{
	Super::PlayAnimation(Section, Montage);
}

void AOni::AttackEnd()
{
	State = EEnemyState::EES_NoState;
	CheckCombatTarget();
}

void AOni::SetHitbox(ECollisionEnabled::Type Collision)
{
	HitBox->SetCollisionEnabled(Collision);
	IgnoreActors.Empty();
}
