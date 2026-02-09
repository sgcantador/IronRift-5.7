// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "Character/CharacterStates.h"
#include "Oni.generated.h"

class UAnimMontage;
class UHealthBarComponent;
class AAIController;
class UPawnSensingComponent;
class UBoxComponent;

UCLASS()
class IRONRIFT_API AOni : public ABaseCharacter
{
	GENERATED_BODY()
	

public:
	AOni();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	/*
	* GetHit
	*/
	virtual void GetHit(const FVector& ImpactPoint) override;
	FName CalculateHitDirection(const FVector& ImpactPoint);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	TArray<AActor*> IgnoreActors;

protected:
	/*
	* Patrol
	*/
	void CheckPatrolTarget();
	void LoseInterest();
	void StartPatrolling();
	AActor* ChoosePatrolTarget();
	/*
	* Combat
	*/
	UFUNCTION()
	void PawnSeen(APawn* SeenPawn);
	void CheckCombatTarget();
	void StartChasing();
	void Attack();
	UFUNCTION()
	void OnBoxOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	/*
	* Timers
	*/
	void StartAttackTimer();
	void ClearAttackTimer();
	void ClearPatrolTimer();
	void PatrolTimerFinished();
	/*
	* Bool Functions
	*/
	bool IsInsideAttackRadious();
	bool IsOutsideAttackRadious();
	bool IsOutsideCombatRadious();
	bool InTargetRange(AActor* Target, double Radious);
	bool CanAttack();
	/*
	* Helper Functions
	*/
	void MoveToTarget(AActor* Target);
	void SpawnHealthBar(bool IsVisible);
	/*
	* Inherited
	*/
	virtual void Die();
	virtual void PlayAnimation(const FName& Section, UAnimMontage* Montage);
	/*
	* Notify
	*/
	UFUNCTION(BlueprintCallable)
	void AttackEnd();
	UFUNCTION(BlueprintCallable)
	void SetHitbox(ECollisionEnabled::Type Collision);
private:
	/*
	* Montages
	*/
	UPROPERTY(EditAnywhere)
	UAnimMontage* HitReact;
	UPROPERTY(EditDefaultsOnly)
	UAnimMontage* DieAnimation;
	UPROPERTY(EditDefaultsOnly)
	UAnimMontage* AttackMontage;
	/*
	* States
	*/
	UPROPERTY(VisibleAnywhere)
	ECharacterAlive Alive = ECharacterAlive::ECA_Alive;
	UPROPERTY(VisibleAnywhere)
	EEnemyState State = EEnemyState::EES_Patrolling;
	/*
	* Timers
	*/
	FTimerHandle PatrolTimer;
	FTimerHandle AttackTimer;
	/*
	* Targets
	*/
	UPROPERTY()
	AActor* CombatTarget;
	UPROPERTY(EditInstanceOnly)
	AActor* PatrolTarget;
	/*
	* Components
	*/
	UPROPERTY(VisibleAnywhere)
	UHealthBarComponent* HealthBarWidget;
	AAIController* EnemyController;
	UPROPERTY(VisibleAnywhere)
	UPawnSensingComponent* PawnSensing;
	UPROPERTY(VisibleAnywhere)
	UBoxComponent* HitBox;
	UPROPERTY(VisibleAnywhere)
	USceneComponent* BoxTraceStart;
	UPROPERTY(VisibleAnywhere)
	USceneComponent* BoxTraceEnd;
	/*
	* Values
	*/
	UPROPERTY(EditAnywhere)
	float Damage = 25.f;
	UPROPERTY(EditAnywhere)
	float CombatRadious = 1000.f;
	UPROPERTY(EditAnywhere)
	double PatrolRadious = 200.f;
	UPROPERTY(EditAnywhere)
	double AttackRadious = 200.f;
	UPROPERTY(EditAnywhere)
	double PatrolSpeed = 250.f;
	UPROPERTY(EditAnywhere)
	double ChaseSpeed = 500.f;
	UPROPERTY(EditAnywhere)
	float AttackMin = 0.5f;
	UPROPERTY(EditAnywhere)
	float AttackMax = 2.f;
	UPROPERTY(EditInstanceOnly)
	TArray<AActor*>PatrolTargets;
};
