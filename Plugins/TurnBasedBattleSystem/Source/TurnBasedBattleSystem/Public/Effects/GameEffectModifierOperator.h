// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "GameEffectModifierOperator.generated.h"

UENUM(BlueprintType)
enum EGameEffectModifierOperator : uint8
{
	Add  UMETA(DisplayName = "Add"),
	Multiply UMETA(DisplayName = "Multiply"),
	Quotient UMETA(DisplayName = "Quotient")
};