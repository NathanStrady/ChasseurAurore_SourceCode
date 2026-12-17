// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_HealthBarComponent.h"
#include "CommonTextBlock.h"
#include "Components/ProgressBar.h"

void UCA_HealthBarComponent::SetHealthPercentage(float HealthPercentage)
{
	HealthBar->SetPercent(HealthPercentage);
}

void UCA_HealthBarComponent::SetHealth(FText NewHealthText)
{
	HealthTextBlock->SetText(NewHealthText);
}
