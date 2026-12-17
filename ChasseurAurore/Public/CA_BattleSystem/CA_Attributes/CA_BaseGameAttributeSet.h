// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Attributes/CA_GameAttributeSet.h"
#include "Attributes/GameAttributeStat.h"
#include "CA_BaseGameAttributeSet.generated.h"


UCLASS()
class CHASSEURAURORE_API UCA_BaseGameAttributeSet : public UCA_GameAttributeSet
{
	GENERATED_BODY()
	
public:
	CA_GAME_ATTRIBUTE_ACCESSORS(UCA_BaseGameAttributeSet, ID)
	CA_GAME_ATTRIBUTE_ACCESSORS(UCA_BaseGameAttributeSet, Health);
	CA_GAME_ATTRIBUTE_ACCESSORS(UCA_BaseGameAttributeSet, MaxHealth);
	CA_GAME_ATTRIBUTE_ACCESSORS(UCA_BaseGameAttributeSet, MovementPoint);


protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
	FGameAttributeStat ID;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
	FGameAttributeStat Health;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
	FGameAttributeStat MaxHealth;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Attributes")
	FGameAttributeStat MovementPoint;
};
