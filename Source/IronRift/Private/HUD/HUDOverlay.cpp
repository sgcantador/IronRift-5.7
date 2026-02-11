// Fill out your copyright notice in the Description page of Project Settings.


#include "HUD/HUDOverlay.h"
#include "Components/ProgressBar.h"

void UHUDOverlay::SetHealthPercent(float Percent)
{
	if (HealthProgressBar)
	{
		HealthProgressBar->SetPercent(Percent);
	}
}

void UHUDOverlay::SetStaminaPercent(float Percent)
{
	if (StaminaProgressBar)
	{
		StaminaProgressBar->SetPercent(Percent);
	}
}
