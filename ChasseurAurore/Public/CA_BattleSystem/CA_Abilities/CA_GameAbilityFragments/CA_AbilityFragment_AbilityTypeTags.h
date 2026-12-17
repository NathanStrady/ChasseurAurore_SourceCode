// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Ability/GameAbilityFragments/GameAbilityFragment.h"
#include "CA_AbilityFragment_AbilityTypeTags.generated.h"


class UCA_GameAbility;

UCLASS()
class CHASSEURAURORE_API UCA_AbilityFragment_AbilityTypeTags : public UGameAbilityFragment
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category="Ability Type Tags")
	FGameplayTagContainer AbilityTypeTagsContainer;
	
	virtual void OnInstanceCreated(UCA_GameAbility* Ability) const override
	{
		
	};
};
