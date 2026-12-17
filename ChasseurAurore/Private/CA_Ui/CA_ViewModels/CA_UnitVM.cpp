// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_ViewModels/CA_UnitVM.h"

#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerDefinition.h"

void UCA_UnitVM::SetID(int32 NewID)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(ID, NewID))
	{
		UE_LOG(LogTemp, Warning, TEXT("UCA_UnitVM::SetID: NewID = %d"), NewID);
	}
}

void UCA_UnitVM::SetBattlerName(const FText& NewBattlerName)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(BattlerName, NewBattlerName))
	{
		UE_LOG(LogTemp, Warning, TEXT("UCA_UnitVM::SetBattlerName: NewBattlerName = %s"), *NewBattlerName.ToString())
	}
}

void UCA_UnitVM::SetPortrait(const FSlateBrush& NewPortrait)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(Portrait, NewPortrait))
	{
		UE_LOG(LogTemp, Warning, TEXT("UCA_UnitVM::SetPortrait"));
	}
}

void UCA_UnitVM::SetBattlerDefinition(const UCA_BattlerDefinition* NewBattlerDefinition)
{
	if (!NewBattlerDefinition)
	{
		SetBattlerName(FText::GetEmpty());
		SetPortrait(FSlateBrush());
		return;
	}
	
	if (UE_MVVM_SET_PROPERTY_VALUE(BattlerDefinition, NewBattlerDefinition))
	{
		UE_LOG(LogTemp, Warning, TEXT("UCA_UnitVM::SetBattlerDefinition"));
	}
	
	SetBattlerName(NewBattlerDefinition->BattlerName);
	SetPortrait(NewBattlerDefinition->BattlerPortrait);
}

void UCA_UnitVM::SetBattlerTempName(const ACA_Battler* Battler)
{
	if (!IsValid(Battler))
	{
		SetBattlerName(FText::GetEmpty());
		return;
	}
	
	SetBattlerName(Battler->GetBattlerName());
}

void UCA_UnitVM::SetCurrentHP(float NewCurrentHP)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(CurrentHP, NewCurrentHP))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthText);
	}
}

void UCA_UnitVM::SetMaxHP(float NewMaxHP)
{
	if (UE_MVVM_SET_PROPERTY_VALUE(MaxHP, NewMaxHP))
	{
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthPercent);
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(GetHealthText);
	}
}

float UCA_UnitVM::GetHealthPercent() const
{
	if (FMath::IsNearlyZero(CurrentHP))
	{
		return 0.0f;
	}
	
	return CurrentHP / MaxHP;
}

FText UCA_UnitVM::GetHealthText() const
{
	return FText::Format(NSLOCTEXT("HUD", "HP", "{0} / {1}"),
		FMath::CeilToInt(CurrentHP), FMath::CeilToInt(MaxHP));
}

