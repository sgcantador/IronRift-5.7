// Fill out your copyright notice in the Description page of Project Settings.


#include "Character/Oni.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"

AOni::AOni()
{
	GetMesh()->SetCollisionObjectType(ECollisionChannel::ECC_WorldDynamic);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
	GetMesh()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
	GetCapsuleComponent()->SetCollisionResponseToChannel(ECollisionChannel::ECC_Camera, ECollisionResponse::ECR_Ignore);
}

void AOni::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AOni::GetHit(const FVector& ImpactPoint)
{
	Super::GetHit(ImpactPoint);
}
