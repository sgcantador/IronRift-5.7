// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "HUDOverlay.generated.h"

/**
 * 
 */
UCLASS()
class IRONRIFT_API UHUDOverlay : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void SetHealthPercent(float Percent);
	void SetStaminaPercent(float Percent);
private:
	UPROPERTY(meta=(BindWidget))
	class UProgressBar* HealthProgressBar;
	UPROPERTY(meta=(BindWidget))
	class UProgressBar* StaminaProgressBar;
};
