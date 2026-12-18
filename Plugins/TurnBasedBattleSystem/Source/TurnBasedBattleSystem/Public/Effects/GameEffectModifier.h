// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameEffectModifierOperator.h"
#include "Attributes/GameAttribute.h"
#include "GameEffectModifier.generated.h"

USTRUCT(BlueprintType)
struct FGameEffectModifier
{
	GENERATED_USTRUCT_BODY();
	
	UPROPERTY(EditAnywhere, Category="Modifier", meta=(DisplayName="Attribute", ToolTip="The attribute this effect reads or modifies when it triggers."))
	FGameAttribute Attribute;
	
	UPROPERTY(EditAnywhere, Category="Modifier", meta=(DisplayName="Modifier Operator"))
	TEnumAsByte<EGameEffectModifierOperator> Operator = Add; 
	
	UPROPERTY(EditAnywhere, Category="Modifier", meta=(DisplayName="Modifier Magnitude"))
	float ModifierMagnitude = 0.f;
};
