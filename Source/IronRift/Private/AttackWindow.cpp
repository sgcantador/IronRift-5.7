// Fill out your copyright notice in the Description page of Project Settings.


#include "AttackWindow.h"
#include "Character/Oni.h"
#include "Character/PlayerCharacter.h"
#include "BaseWeapon.h"

void UAttackWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration)
{
	AOni* Oni = Cast<AOni>(MeshComp->GetOwner());
	if (Oni)
	{
		Oni->Engage();
		Oni->IgnoreActors.Empty();
	}
	APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (Player)
	{
		Player->GetWeapon()->IgnoreActors.Empty();
	}
}
void UAttackWindow::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime)
{
	APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (Player)
	{
		Player->GetWeapon()->DoAttackTrace();
	}
	AOni* Oni = Cast<AOni>(MeshComp->GetOwner());
	if (Oni)
	{
		Oni->AttackTrace();
	}
}
void UAttackWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation)
{
	AOni* Oni = Cast<AOni>(MeshComp->GetOwner());
	if (Oni)
	{
		Oni->Disengage();
		Oni->IgnoreActors.Empty();
	}
	APlayerCharacter* Player = Cast<APlayerCharacter>(MeshComp->GetOwner());
	if (Player)
	{
		Player->GetWeapon()->IgnoreActors.Empty();
	}
}