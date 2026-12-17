// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_ViewModels/CA_MonsterVM.h"

void UCA_MonsterVM::SetTurnBeforeAction(int32 NewValue)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(TurnBeforeAction, NewValue))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetCountdownText);
	}
}

FText UCA_MonsterVM::GetCountdownText() const
{
	return FText::AsNumber(TurnBeforeAction);
}