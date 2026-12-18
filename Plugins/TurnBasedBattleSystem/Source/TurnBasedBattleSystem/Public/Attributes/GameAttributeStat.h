// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameAttributeStat.generated.h"

USTRUCT(BlueprintType)
struct TURNBASEDBATTLESYSTEM_API FGameAttributeStat
{
	GENERATED_USTRUCT_BODY()
	
	FGameAttributeStat()
	{
		BaseValue = 0.0f;
		CurrentValue = 0.0f;
	}
	
	FGameAttributeStat(const float DefaultValue)
	{
		BaseValue = DefaultValue;
		CurrentValue = DefaultValue;
	}
	
public:
	float GetBaseValue() const
	{
		return BaseValue;
	}
	
	float GetCurrentValue() const
	{
		return CurrentValue;
	}
	
	void SetBaseValue(const float NewBaseValue)
	{
		this->BaseValue = NewBaseValue;
	}
	
	void SetCurrentValue(const float NewCurrentValue)
	{
		this->CurrentValue = NewCurrentValue;
	}
	
protected:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	float BaseValue = 0.0f;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere)
	float CurrentValue = 0.0f; 
};