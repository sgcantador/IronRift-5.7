// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "AttributeComponent.generated.h"


UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class IRONRIFT_API UAttributeComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	UAttributeComponent();
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	FORCEINLINE float GetHealthPercent() { return Health / MaxHealth; }
	FORCEINLINE float GetStaminaPercent() { return Stamina / MaxStamina; }
	FORCEINLINE float GetStamina() { return Stamina; }
	void ConsumeStamina(float StaminaConsumption);
	void RegenerateStamina(float StaminaRegen);
	void RecieveDamage(float Damage);
	FORCEINLINE bool IsAlive() { return Health > 0.f; }

protected:

	virtual void BeginPlay() override;

private:	
	UPROPERTY(EditAnywhere)
	float Health;
	UPROPERTY(EditAnywhere)
	float MaxHealth;
	UPROPERTY(EditAnywhere)
	float Stamina;
	UPROPERTY(EditAnywhere)
	float MaxStamina;
};
