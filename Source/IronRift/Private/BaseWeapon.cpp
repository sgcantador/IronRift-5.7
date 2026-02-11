// Fill out your copyright notice in the Description page of Project Settings.


#include "BaseWeapon.h"
#include "Components/StaticMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/BoxComponent.h"
#include "Character/PlayerCharacter.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Interfaces/HitInterface.h"
#include "Kismet/GameplayStatics.h"

ABaseWeapon::ABaseWeapon()
{
	BoxTraceStart = CreateDefaultSubobject<USceneComponent>(TEXT("StartPoint"));
	BoxTraceStart->SetupAttachment(GetRootComponent(),TEXT("Start"));
	BoxTraceEnd = CreateDefaultSubobject<USceneComponent>(TEXT("EndPoint"));
	BoxTraceEnd->SetupAttachment(GetRootComponent(),TEXT("End"));
}

void ABaseWeapon::Equip(USceneComponent* InParent, FName InSocketName)
{
	AttachMeshToSocket(InParent, InSocketName);
	ItemMesh->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	ItemMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Overlap);
	ItemMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Ignore);
	if (PickupRange)
	{
		PickupRange->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	}
}

void ABaseWeapon::AttachMeshToSocket(USceneComponent* InParent, const FName& InSocketName)
{
	FAttachmentTransformRules TransformRules(EAttachmentRule::SnapToTarget, true);
	ItemMesh->AttachToComponent(InParent, TransformRules, InSocketName);
}

void ABaseWeapon::SetOwner(APlayerCharacter* PlayerOwner)
{
	Owner = PlayerOwner;
}

void ABaseWeapon::DoAttackTrace()
{
	const FVector Start = BoxTraceStart->GetComponentLocation();
	const FVector End = BoxTraceEnd->GetComponentLocation();

	TArray<AActor*> ActorsToIgnore;
	for (AActor* Actor : IgnoreActors)
	{
		ActorsToIgnore.AddUnique(Actor);
	}
	ActorsToIgnore.Add(this);
	ActorsToIgnore.Add(GetOwner());
	TArray<FHitResult> BoxHit;
	UKismetSystemLibrary::BoxTraceMulti(
		this,
		Start,
		End,
		FVector(20.f, 20.f, 20.f),
		BoxTraceStart->GetComponentRotation(),
		UEngineTypes::ConvertToTraceType(ECC_GameTraceChannel1),
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		BoxHit,
		true
	);
	for (const FHitResult& Hit : BoxHit)
	{
		AActor* HitActor = Hit.GetActor();
		if (!HitActor || HitActor->ActorHasTag(TEXT("Player"))) continue;

		if (IgnoreActors.Contains(HitActor)) continue;

		
		if (IHitInterface* HitInterface = Cast<IHitInterface>(HitActor))
		{
			UGameplayStatics::ApplyDamage(
				HitActor,
				Damage,
				GetInstigator()->GetController(),
				this,
				UDamageType::StaticClass()
			);
			HitInterface->GetHit(Hit.ImpactPoint);
		}

		IgnoreActors.AddUnique(HitActor);
	}
}

void ABaseWeapon::BeginPlay()
{
	Super::BeginPlay();
}

void ABaseWeapon::PlayerDeath()
{
	if (Owner && !(Owner->IsAlive()))
	{
		SetLifeSpan(2.f);
	}
}