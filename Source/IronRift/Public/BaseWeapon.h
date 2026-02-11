// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "BaseWeapon.generated.h"

class USkeletalMeshComponent;
class UBoxComponent;
class USceneComponent;
class APlayerCharacter;

UCLASS()
class IRONRIFT_API ABaseWeapon : public AItem
{
	GENERATED_BODY()
	
public:
	ABaseWeapon();
	void Equip(USceneComponent* InParent, FName InSocketName);
	void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName);
	void SetOwner(APlayerCharacter* PlayerOwner);
	TArray<AActor*> IgnoreActors;
	void DoAttackTrace();
	void PlayerDeath();
protected:
	virtual void BeginPlay() override;
private:
	UPROPERTY(VisibleAnywhere)
	USceneComponent* BoxTraceStart;
	UPROPERTY(VisibleAnywhere)
	USceneComponent* BoxTraceEnd;
	UPROPERTY(EditAnywhere)
	float Damage = 25.f;
	APlayerCharacter* Owner;
};
