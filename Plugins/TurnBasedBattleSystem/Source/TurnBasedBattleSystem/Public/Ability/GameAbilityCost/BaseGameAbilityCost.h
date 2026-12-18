// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "BaseGameAbilityCost.generated.h"

class UCA_GameAbility;

UCLASS(Abstract, BlueprintType, DefaultToInstanced, EditInlineNew)
class TURNBASEDBATTLESYSTEM_API UBaseGameAbilityCost : public UObject
{
	GENERATED_BODY()
	
public:
	virtual bool CheckCost(const UCA_GameAbility* Ability) const { return true; }
	virtual void ApplyCost(const UCA_GameAbility* Ability) const {}
	
};
