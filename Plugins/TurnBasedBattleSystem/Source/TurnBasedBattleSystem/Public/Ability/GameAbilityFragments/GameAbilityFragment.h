// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameAbilityFragment.generated.h"


class UCA_GameAbility;

UCLASS(Abstract, BlueprintType, DefaultToInstanced, EditInlineNew)
class TURNBASEDBATTLESYSTEM_API UGameAbilityFragment : public UObject
{
	GENERATED_BODY()
	
public:
	virtual void OnInstanceCreated(UCA_GameAbility* Ability) const {}
};
