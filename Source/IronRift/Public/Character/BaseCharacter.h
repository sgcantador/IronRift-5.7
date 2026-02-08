
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Interfaces/HitInterface.h"
#include "BaseCharacter.generated.h"


class UAttributeComponent;

UCLASS()
class IRONRIFT_API ABaseCharacter : public ACharacter, public IHitInterface
{
	GENERATED_BODY()

public:

	ABaseCharacter();
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

	virtual void GetHit(const FVector& ImpactPoint) override;
	FName CalculateHitDirection(const FVector& ImpactPoint);
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;
protected:
	UPROPERTY(VisibleAnywhere)
	UAttributeComponent* Attributes;
	void Die();
	void PlayAnimation(const FName& Section, UAnimMontage* Montage);
};
