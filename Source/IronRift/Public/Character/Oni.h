// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "Character/CharacterStates.h"
#include "Oni.generated.h"

class UAnimMontage;
class UHealthBarComponent;
class AAIController;

UCLASS()
class IRONRIFT_API AOni : public ABaseCharacter
{
	GENERATED_BODY()
	

public:
	AOni();
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	AActor* ChoosePatrolTarget();
	virtual void GetHit(const FVector& ImpactPoint) override;
	FName CalculateHitDirection(const FVector& ImpactPoint);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
	void SpawnHealthBar(bool IsVisible);

protected:
	virtual void Die();
	bool InTargetRange(AActor* Target, double Radious);
	void MoveToTarget(AActor* Target);
private:
	float GroundSpeed;
	UPROPERTY(EditAnywhere)
	UAnimMontage* HitReact;
	UPROPERTY(VisibleAnywhere)
	UHealthBarComponent* HealthBarWidget;
	UPROPERTY(EditDefaultsOnly)
	UAnimMontage* DieAnimation;
	UPROPERTY(VisibleAnywhere)
	ECharacterAlive Alive = ECharacterAlive::ECA_Alive;
	UPROPERTY()
	AActor* CombatTarget;
	UPROPERTY(EditAnywhere)
	float CombatRadious = 1000.f;
	UPROPERTY(EditInstanceOnly)
	AActor* PatrolTarget;
	UPROPERTY(EditInstanceOnly)
	TArray<AActor*>PatrolTargets;
	AAIController* EnemyController;
	double PatrolRadious = 200.f;
	FTimerHandle PatrolTimer;
	void PatrolTimerFinished();
};
