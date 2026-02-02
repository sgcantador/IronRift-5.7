// Fill out your copyright notice in the Description page of Project Settings.


#include "Item.h"
#include "Components/CapsuleComponent.h"
#include "Character/PlayerCharacter.h"



AItem::AItem()
{
	PrimaryActorTick.bCanEverTick = true;
	
	ItemMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = ItemMesh;
	Capsule = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Capsule"));
	Capsule->SetupAttachment(GetRootComponent());
	PickupRange = CreateDefaultSubobject<UCapsuleComponent>(TEXT("PickupRange"));
	PickupRange->SetupAttachment(GetRootComponent());
	PickupRange->SetCapsuleHalfHeight(150.f);
	PickupRange->SetCapsuleRadius(200.f);
	PickupRange->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PickupRange->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
	PickupRange->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Overlap);
}


void AItem::BeginPlay()
{
	Super::BeginPlay();

	PickupRange->OnComponentBeginOverlap.AddDynamic(this, &AItem::OnBeginOverlap);
}

void AItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AItem::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	APlayerCharacter* Character = Cast<APlayerCharacter>(OtherActor);
	if (Character)
	{
		Character->SetOverlappingItem(this);
	}
}

void AItem::OnEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	APlayerCharacter* Character = Cast<APlayerCharacter>(OtherActor);
	if (Character)
	{
		Character->SetOverlappingItem(nullptr);
	}
}

