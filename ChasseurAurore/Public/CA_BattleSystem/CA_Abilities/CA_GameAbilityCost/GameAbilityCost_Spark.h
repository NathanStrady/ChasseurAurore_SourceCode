// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ability/GameAbilityCost/BaseGameAbilityCost.h"
#include "GameAbilityCost_Spark.generated.h"


UCLASS()
class CHASSEURAURORE_API UGameAbilityCost_Spark : public UBaseGameAbilityCost
{
	GENERATED_BODY()
	
public:
	virtual bool CheckCost(const UCA_GameAbility* Ability) const override;
	virtual void ApplyCost(const UCA_GameAbility* Ability) const override;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category="Spark")
	int32 SparkAmount = 0;
	
};
