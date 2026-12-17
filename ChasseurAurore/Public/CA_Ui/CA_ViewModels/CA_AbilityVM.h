// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "Ability/CA_GameAbility.h"
#include "Effects/CA_GameEffect.h"
#include "Styling/SlateBrush.h"

#include "CA_AbilityVM.generated.h"

/**
 * Ability informations : name, icon, cost, range, description, usability
 */

class UCA_GameAbility;
class UCA_AbilitySystemComponent;
class UTexture2D;

UCLASS()
class CHASSEURAURORE_API UCA_AbilityVM : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure)
	TSubclassOf<UCA_GameAbility> GetAbilityClass() const { return Ability ? Ability->GetClass() : nullptr; }

	UFUNCTION(BlueprintPure)
	UCA_GameAbility* GetAbility() const { return Ability; }
	
	void Init(UCA_AbilitySystemComponent* InASC, UCA_GameAbility* InAbility);
	
	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "Ability")
	FSlateBrush AbilityIconBrush;
	
	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "Ability")
	FSlateBrush AbilityRangeBrush;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "Ability")
	FText AbilityName;
	
	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "Ability")
	FString AbilityCost;
	
	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "Ability")
	FString AbilityDamage;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "Ability")
	FText AbilityDescription;
	
protected:
	
	UPROPERTY() 
	TObjectPtr<UCA_AbilitySystemComponent> ASC;
	
	UPROPERTY()
	TObjectPtr<UCA_GameAbility> Ability;
};
