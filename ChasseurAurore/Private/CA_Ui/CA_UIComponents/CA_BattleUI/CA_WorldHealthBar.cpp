// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_WorldHealthBar.h"

#include "Components/ProgressBar.h"

void UCA_WorldHealthBar::SetCurrentHealth(float NewHealth)
{
	CurrentHealth = FMath::Clamp(NewHealth, 0.f, MaxHealth);
	UpdateHealthBar();
}

void UCA_WorldHealthBar::SetMaxHealth(float NewMaxHealth)
{
	MaxHealth = FMath::Max(NewMaxHealth, 1.f);
	CurrentHealth = FMath::Min(CurrentHealth, MaxHealth);
	UpdateHealthBar();
}

float UCA_WorldHealthBar::GetHealthBarPercent() const
{
	return MaxHealth > 0.f ? CurrentHealth / MaxHealth : 0.f;
}

void UCA_WorldHealthBar::NativePreConstruct()
{
	Super::NativePreConstruct();
	UpdateHealthBar();
}

void UCA_WorldHealthBar::NativeConstruct()
{
	Super::NativeConstruct();
	UpdateHealthBar();
}

void UCA_WorldHealthBar::UpdateHealthBar()
{
	if (HealthBar)
	{
		HealthBar->SetPercent(GetHealthBarPercent());
	}
}


