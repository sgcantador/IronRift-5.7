// Fill out your copyright notice in the Description page of Project Settings.


#include "AttributeComponent.h"

UAttributeComponent::UAttributeComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UAttributeComponent::BeginPlay()
{
	Super::BeginPlay();

	
}


void UAttributeComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

}

void UAttributeComponent::ConsumeStamina(float StaminaConsumption)
{
	Stamina = FMath::Clamp(Stamina - StaminaConsumption, 0, MaxStamina);
}

void UAttributeComponent::RegenerateStamina(float StaminaRegen)
{
	Stamina = FMath::Clamp(Stamina + StaminaRegen, 0, MaxStamina);
}

void UAttributeComponent::RecieveDamage(float Damage)
{
	Health = FMath::Clamp(Health - Damage, 0.f, MaxHealth);
}

