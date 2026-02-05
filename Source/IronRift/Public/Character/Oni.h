// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Character/BaseCharacter.h"
#include "Oni.generated.h"

class UAnimMontage;
class UHealthBarComponent;

UCLASS()
class IRONRIFT_API AOni : public ABaseCharacter
{
	GENERATED_BODY()
	

public:
	AOni();
	virtual void Tick(float DeltaTime) override;
	virtual void GetHit(const FVector& ImpactPoint) override;

private:
	float GroundSpeed;
	UPROPERTY(EditAnywhere)
	UAnimMontage* HitReact;
	UPROPERTY(VisibleAnywhere)
	UHealthBarComponent* HealthBarWidget;
};
