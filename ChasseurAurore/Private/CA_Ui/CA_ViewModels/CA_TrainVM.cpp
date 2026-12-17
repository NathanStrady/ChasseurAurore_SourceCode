// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_ViewModels/CA_TrainVM.h"

#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"

void UCA_TrainVM::BindToBattleManager(UCA_BattleManager* InBattleManager)
{
	Unbind();

	if (!InBattleManager)
	{
		SetIsActive(false);
		return;
	}

	BattleManager = InBattleManager;
	InBattleManager->OnContchouctorNextPushScheduled.AddDynamic(this, &UCA_TrainVM::HandleNextPushScheduled);
	InBattleManager->OnBattleDestroyed.AddDynamic(this, &UCA_TrainVM::HandleBattleDestroyed);
	
	const UCA_Battle* Battle = InBattleManager->GetCurrentBattle();
	RefreshFromContchouctor(Battle ? Battle->GetConductor() : nullptr);
}

void UCA_TrainVM::Unbind()
{
	if (UCA_BattleManager* Manager = BattleManager.Get())
	{
		Manager->OnContchouctorNextPushScheduled.RemoveDynamic(this, &UCA_TrainVM::HandleNextPushScheduled);
		Manager->OnBattleDestroyed.RemoveDynamic(this, &UCA_TrainVM::HandleBattleDestroyed);
	}
	BattleManager.Reset();
}

void UCA_TrainVM::SetCyclesBeforePush(int32 NewValue)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(CyclesBeforePush, NewValue))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetCountdownText);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsPushImminent);
	}
}

void UCA_TrainVM::SetPushDirection(const FIntPoint& NewValue)
{
	UE_MVVM_SET_PROPERTY_VALUE(PushDirection, NewValue);
}

void UCA_TrainVM::SetIsActive(bool bNewValue)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(bIsActive, bNewValue))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetCountdownText);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(IsPushImminent);
	}
}

FText UCA_TrainVM::GetCountdownText() const
{
	return bIsActive ? FText::Format(NSLOCTEXT("HUD", "Cycles", "Movement train in {0} cycles"), 
		CyclesBeforePush) : FText::GetEmpty();
}

void UCA_TrainVM::HandleNextPushScheduled(const FIntPoint& Direction, int32 RoundsRemaining)
{
	SetPushDirection(Direction);
	SetCyclesBeforePush(RoundsRemaining);
	SetIsActive(true);
}

void UCA_TrainVM::HandleBattleDestroyed(UCA_Battle* Battle)
{
	SetIsActive(false);
}

void UCA_TrainVM::RefreshFromContchouctor(const UCA_BattlePhase_Contchouctor* Contchouctor)
{
	if (!Contchouctor || !Contchouctor->IsActive())
	{
		SetIsActive(false);
		return;
	}

	SetPushDirection(Contchouctor->GetNextDirection());
	SetCyclesBeforePush(Contchouctor->GetCyclesUntilNextPush());
	SetIsActive(true);
}
