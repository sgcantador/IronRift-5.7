// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "BaseWeapon.generated.h"

class USkeletalMeshComponent;

UCLASS()
class IRONRIFT_API ABaseWeapon : public AItem
{
	GENERATED_BODY()
	
public:
	ABaseWeapon();
	void Equip(USceneComponent* InParent, FName InSocketName);
	virtual void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult) override;
	void AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName);
};
