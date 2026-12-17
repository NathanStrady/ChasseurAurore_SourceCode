// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_ViewModels/CA_AbilityVM.h"
#include "CA_BattleSystem/CA_Abilities/CA_BaseGameAbility.h"
#include "CA_BattleSystem/CA_AbilitySystemComponent/CA_BaseAbilitySystemComponent.h"
#include "Engine/Texture2D.h"

void UCA_AbilityVM::Init(UCA_AbilitySystemComponent* InASC, UCA_GameAbility* InAbility)
{
	ASC = InASC;
	Ability = InAbility;

	if (!IsValid(Ability))
		return;

	const UCA_BaseGameAbility* BaseAbility = Cast<UCA_BaseGameAbility>(Ability);
	if (!BaseAbility)
	{
		UE_LOG(LogTemp, Warning, TEXT("UCA_AbilityVM::Init: '%s' is not a UCA_BaseGameAbility"), *GetNameSafe(Ability));
		return;
	}

	FSlateBrush Brush;
	if (UTexture2D* Icon = BaseAbility->GetAbilityIcon())
	{
		Brush.SetResourceObject(Icon);
		Brush.ImageSize = FVector2D(Icon->GetSizeX(), Icon->GetSizeY());
	}

	UE_MVVM_SET_PROPERTY_VALUE(AbilityIconBrush, Brush);
	UE_MVVM_SET_PROPERTY_VALUE(AbilityName, BaseAbility->GetAbilityName());
	UE_MVVM_SET_PROPERTY_VALUE(AbilityDescription, BaseAbility->GetAbilityDescription());
}


