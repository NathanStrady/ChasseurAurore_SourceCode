// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ability/GameAbilityFragments/GameAbilityFragment.h"
#include "CA_BattleSystem/CA_Abilities/CA_GridAbility.h"
#include "CA_AbilityFragment_GridAction.generated.h"

class UGridActionBase;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_AbilityFragment_GridAction : public UGameAbilityFragment
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category="Targeting Action")
	TSubclassOf<UGridActionBase> GetTargetingActionClass() const { return TargetingActionClass; }
	
	virtual void OnInstanceCreated(UCA_GameAbility* Ability) const override
	{
		if (!Ability)
		{
			return;
		}
		
		UCA_GridAbility* GridAbility = Cast<UCA_GridAbility>(Ability);
		if (!GridAbility)
		{
			return;
		}
		
		GridAbility->SetTargetingAction(GetTargetingActionClass()); 
	}

protected:
	UPROPERTY(EditDefaultsOnly, Category="Targeting Action")
	TSubclassOf<UGridActionBase> TargetingActionClass;
};
