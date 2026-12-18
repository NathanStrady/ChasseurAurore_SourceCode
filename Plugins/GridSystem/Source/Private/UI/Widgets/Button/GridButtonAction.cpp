// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/Widgets/Button/GridButtonAction.h"
#include "CommonTextBlock.h"
#include "Actions/GridActionBase.h"
#include "Actions/GridInteractionComponent.h"


UGridButtonAction::UGridButtonAction(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bSelectable = true;
	bToggleable = true;
}


void UGridButtonAction::NativePreConstruct()
{
	Super::NativePreConstruct();

	if (GridButtonAction_TextBlock)
	{
		GridButtonAction_TextBlock->SetText(GridButtonAction_ActionText);
	}

	if (GridButtonAction_SecondaryTextBlock)
	{
		GridButtonAction_SecondaryTextBlock->SetText(GridButtonAction_SecondaryText);
		GridButtonAction_SecondaryTextBlock->SetVisibility(GridButtonAction_SecondaryText.IsEmpty()
		   ? ESlateVisibility::Collapsed
		   : ESlateVisibility::SelfHitTestInvisible);
	}

	if (GridButtonAction_IconImage)
	{
		const bool bHasIcon = GridButtonAction_Icon.GetResourceObject() != nullptr;
		GridButtonAction_IconImage->SetBrush(GridButtonAction_Icon);
		GridButtonAction_IconImage->SetVisibility(bHasIcon ? ESlateVisibility::SelfHitTestInvisible : ESlateVisibility::Collapsed);
	}

	SetToolTipText(GridButtonAction_TooltipText);
}

void UGridButtonAction::NativeDestruct()
{
	if (IsValid(InteractionComponent))
	{
		InteractionComponent->OnSelectedActionChanged.RemoveDynamic(this, &UGridButtonAction::InternalOnSelectedActionChanged);
	}
	Super::NativeDestruct();
}

void UGridButtonAction::SetActionEnabled(bool bEnabled, const FText& DisabledReason)
{
	SetIsEnabled(bEnabled);
	SetToolTipText(bEnabled || DisabledReason.IsEmpty() ? GridButtonAction_TooltipText : DisabledReason);

	// A disabled button must not keep its action armed. NativeOnDeselected clears it.
	if (!bEnabled && GetSelected())
	{
		SetIsSelected(false, false);
	}
}

void UGridButtonAction::SetSecondaryText(const FText& NewText)
{
	GridButtonAction_SecondaryText = NewText;
	if (GridButtonAction_SecondaryTextBlock)
	{
		GridButtonAction_SecondaryTextBlock->SetText(NewText);
		GridButtonAction_SecondaryTextBlock->SetVisibility(NewText.IsEmpty()
		   ? ESlateVisibility::Collapsed
		   : ESlateVisibility::SelfHitTestInvisible);
	}
}

void UGridButtonAction::NativeOnSelected(bool bBroadcast)
{
	Super::NativeOnSelected(bBroadcast);
	if (IsValid(InteractionComponent) && GridButtonAction_Action && !IsMyActionSelected())
	{
		InteractionComponent->SetSelectedAction(GridButtonAction_Action);
	}
}

void UGridButtonAction::NativeOnDeselected(bool bBroadcast)
{
	Super::NativeOnDeselected(bBroadcast);
	if (IsValid(InteractionComponent) && GridButtonAction_Action && IsMyActionSelected())
	{
		InteractionComponent->SetSelectedAction(nullptr);
	}
}

bool UGridButtonAction::IsMyActionSelected() const
{
	if (!IsValid(InteractionComponent))
	{
		return false;
	}
	const UGridActionBase* Current = InteractionComponent->GetSelectedAction();
	return IsValid(Current) && Current->GetClass() == GridButtonAction_Action.GetClass();
}

void UGridButtonAction::InternalOnSelectedActionChanged(const UGridActionBase* Action)
{
	const bool bIsMyAction = IsMyActionSelected();
	SetIsSelected(bIsMyAction, false);
}

void UGridButtonAction::NativeConstruct()
{
	Super::NativeConstruct();
	const APlayerController* PC = GetOwningPlayer();
	if (!ensureMsgf(IsValid(PC), TEXT("UButton_Action::NativeConstruct(): Player Controller is invalid.")))
	{
		return;
	}
	
	InteractionComponent = PC->FindComponentByClass<UGridInteractionComponent>();
	if (!ensureMsgf(IsValid(InteractionComponent), TEXT("UGridButtonAction::NativeConstruct(): No UGridInteractionComponent on %s."), *GetNameSafe(PC)))
	{
		return;
	}
	InteractionComponent->OnSelectedActionChanged.AddUniqueDynamic(this, &UGridButtonAction::InternalOnSelectedActionChanged);
	InternalOnSelectedActionChanged(InteractionComponent->GetSelectedAction());
}
