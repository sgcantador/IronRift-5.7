

#include "Character/BaseCharacter.h"
#include "Components/CapsuleComponent.h"
#include "AttributeComponent.h"
#include "Character/CharacterStates.h"


ABaseCharacter::ABaseCharacter()
{

	PrimaryActorTick.bCanEverTick = true;

	Attributes = CreateDefaultSubobject<UAttributeComponent>(TEXT("Attributes"));
}

void ABaseCharacter::BeginPlay()
{
	Super::BeginPlay();
	
}

void ABaseCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseCharacter::GetHit(const FVector& ImpactPoint)
{

}
FName ABaseCharacter::CalculateHitDirection(const FVector& ImpactPoint)
{
	//Get the forward(Where is looking)
	const FVector Forward = GetActorForwardVector();
	//Get the vector from the impact point to the actor location (normalized)
	const FVector ToHit = (ImpactPoint - GetActorLocation()).GetSafeNormal();
	//Get the cos of the angle created by the actor forward and where it got hit
	const double CosTheta = FVector::DotProduct(Forward, ToHit);
	//Get the angle by doing acos of the cos of that angle
	double Theta = FMath::Acos(CosTheta);
	//Change it to degrees
	Theta = FMath::RadiansToDegrees(Theta);
	//Do the crossProduct to make it 2 dimensional
	const FVector CrossProduct = FVector::CrossProduct(Forward, ToHit);
	//if hit from above crossProduct will be negative so we get rid of that posibility to make it two dimensional
	if (CrossProduct.Z < 0)
	{
		Theta *= -1.f;
	}
	//We make it so the default is from the back
	FName Section = TEXT("Back");
	//Now select the side from the angle
	if (Theta >= -45.f && Theta <= 45.f)
	{
		Section = TEXT("Front");
	}
	else if (Theta >= -135.f && Theta < -45.f)
	{
		Section = TEXT("Left");
	}
	else if (Theta >= 45.f && Theta < 135.f)
	{
		Section = TEXT("Right");
	}
	return Section;
}
float ABaseCharacter::TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser)
{
	if (Attributes)
	{
		Attributes->RecieveDamage(DamageAmount);
	}
	return DamageAmount;
}

void ABaseCharacter::Die()
{
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetLifeSpan(3.f);
}

void ABaseCharacter::PlayAnimation(const FName& Section, UAnimMontage* Montage)
{
	UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance();
	if (AnimInstance && Montage)
	{
		AnimInstance->Montage_Play(Montage);
		AnimInstance->Montage_JumpToSection(Section, Montage);
	}
}