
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
	
	virtual void Tick(float DeltaTime) override;
	virtual void GetHit(const FVector& ImpactPoint) override;

protected:
	virtual void BeginPlay() override;
	UPROPERTY(VisibleAnywhere)
	UAttributeComponent* Attributes;
	void Die();
};
