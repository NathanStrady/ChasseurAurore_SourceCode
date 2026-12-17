// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_TrainMovementUI.h"

#include "Components/Image.h"

void UCA_TrainMovementUI::ChangeDirectionImage(FIntPoint Direction)
{
	if (!PushDirectionImage)
	{
		return;
	}

	if (const FSlateBrush* Brush = PushDirectionImages.Find(Direction))
	{
		PushDirectionImage->SetBrush(*Brush);
		PushDirectionImage->SetVisibility(ESlateVisibility::HitTestInvisible);
	}
	else
	{
		PushDirectionImage->SetVisibility(ESlateVisibility::Collapsed); 
	}
}
