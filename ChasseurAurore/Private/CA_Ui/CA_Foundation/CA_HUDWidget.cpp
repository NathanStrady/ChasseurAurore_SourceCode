// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Foundation/CA_HUDWidget.h"

#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_AbilityToolTip.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_BattlerAbilitiesUI.h"
#include "CA_Ui/CA_ViewModels/CA_AbilityVM.h"

TOptional<FUIInputConfig> UCA_HUDWidget::GetDesiredInputConfig() const
{
	return FUIInputConfig(
		ECommonInputMode::All,
		EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown,
		EMouseLockMode::DoNotLock,
		 false);
}

void UCA_HUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (!ensure(BattlerUIInfo))
	{
		UE_LOG(LogTemp, Error, TEXT("BattlerUIInfo is null"));
	}
	
	if (!ensure(BattlerAbilitiesUI))
	{
		UE_LOG(LogTemp, Error, TEXT("BattlerAbilitiesUI is null"));
	}
	
	if (!ensure(AbilityTooltip))
	{
		UE_LOG(LogTemp, Error, TEXT("AbilityTooltip is null"));
	}
	
	if (!ensure(EndCycleButton))
	{
		UE_LOG(LogTemp, Error, TEXT("EndCycleButton is null"));
	}
	
	BattlerAbilitiesUI->OnAbilityHoveredSignature.AddUObject(this, &UCA_HUDWidget::OnAbilityHoverChanged);
	AbilityTooltip->SetVisibility(ESlateVisibility::Hidden);
}

void UCA_HUDWidget::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (!ensureMsgf(BattlerAbilitiesUI && AbilityTooltip && BattlerUIInfo
		&& TrainMovementUI && EndCycleButton && EndBattlerTurnButton,
		TEXT("UCA_HUDWidget: a BindWidget is missing in the WBP")))
	{
		return;
	}

	BattlerAbilitiesUI->OnAbilityHoveredSignature.AddUObject(this, &UCA_HUDWidget::OnAbilityHoverChanged);
	AbilityTooltip->SetVisibility(ESlateVisibility::Hidden);
}

void UCA_HUDWidget::NativeDestruct()
{
	BattlerAbilitiesUI->OnAbilityHoveredSignature.RemoveAll(this);
	Super::NativeDestruct();
}

void UCA_HUDWidget::OnAbilityHoverChanged(UCA_AbilityVM* AbilityVM, bool bHovered)
{
	if (!AbilityTooltip) return;
	
	if (bHovered && IsValid(AbilityVM))
	{
		AbilityTooltip->SetAbilityVM(AbilityVM);
		AbilityTooltip->UpdateAbilityToolTip();
		AbilityTooltip->SetVisibility(ESlateVisibility::HitTestInvisible);
	} else
	{
		AbilityTooltip->SetVisibility(ESlateVisibility::Hidden);
	}
}
