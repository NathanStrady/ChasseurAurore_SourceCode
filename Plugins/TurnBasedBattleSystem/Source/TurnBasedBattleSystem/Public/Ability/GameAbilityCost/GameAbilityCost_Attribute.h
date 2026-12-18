// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseGameAbilityCost.h"
#include "Attributes/GameAttribute.h"
#include "GameAbilityCost_Attribute.generated.h"


UCLASS()
class TURNBASEDBATTLESYSTEM_API UGameAbilityCost_Attribute : public UBaseGameAbilityCost
{
	GENERATED_BODY()
	
public:
	virtual bool CheckCost(const UCA_GameAbility* Ability) const override;
	virtual void ApplyCost(const UCA_GameAbility* Ability) const override;

protected:
	UPROPERTY(EditDefaultsOnly, Category="Cost")
	FGameAttribute Attribute;

	UPROPERTY(EditDefaultsOnly, Category="Cost", meta=(ClampMin="0"))
	float Amount = 0.f;
};
