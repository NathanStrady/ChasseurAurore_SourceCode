// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameAbilityFragment.h"
#include "Ability/CA_GameAbility.h"
#include "GameAbilityFragment_Cost.generated.h"

class UBaseGameAbilityCost;

UCLASS()
class TURNBASEDBATTLESYSTEM_API UGameAbilityFragment_Cost : public UGameAbilityFragment
{
	GENERATED_BODY()
	
public:
	virtual void OnInstanceCreated(UCA_GameAbility* Ability) const override
	{
		if (!Ability)
		{
			return;
		}
		
		Ability->SetCosts(Costs);
	}
	
protected:
	UPROPERTY(EditDefaultsOnly, Instanced, Category="Costs")
	TArray<TObjectPtr<UBaseGameAbilityCost>> Costs;
};
