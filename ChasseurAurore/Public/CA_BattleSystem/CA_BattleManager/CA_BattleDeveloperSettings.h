// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "CA_BattleDeveloperSettings.generated.h"


class UCA_GameEffect;
class UCA_BattleDefinition;

UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Battle"))
class CHASSEURAURORE_API UCA_BattleDeveloperSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UCA_BattleDeveloperSettings();
	
	UPROPERTY(Config, EditAnywhere, Category="Battle")
	TSoftObjectPtr<UCA_BattleDefinition> DefaultBattleDefinition;
	
	UPROPERTY(Config, EditAnywhere, Category="Push")
	TSoftClassPtr<UCA_GameEffect> CollisionEffect;
};
