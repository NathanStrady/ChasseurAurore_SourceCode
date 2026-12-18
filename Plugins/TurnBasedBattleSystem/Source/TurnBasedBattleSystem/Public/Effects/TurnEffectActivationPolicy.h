// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "TurnEffectActivationPolicy.generated.h"

UENUM(BlueprintType)
enum ETurnEffectActivationPolicy : uint8
{
	OnTurnStart  UMETA(DisplayName = "On Turn Started", ToolTip = "The effect triggers at the start of the owner's turn."),
	OnTurnEnd UMETA(DisplayName = "On Turn Ended", ToolTip = "The effect triggers at the end of the owner's turn."),
};