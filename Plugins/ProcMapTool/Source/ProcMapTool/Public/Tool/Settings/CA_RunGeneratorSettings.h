// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "Map/WagonType.h"
#include "CA_RunGeneratorSettings.generated.h"

class UCA_RunConfiguration;
/**
 * 
 */
UCLASS(Config=Game, DefaultConfig, meta=(DisplayName="Run Generator"))
class PROCMAPTOOL_API UCA_RunGeneratorSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UPROPERTY(Config, EditAnywhere, Category="Configuration")
	TSoftObjectPtr<UCA_RunConfiguration> RunConfiguration;
	
	// Nathan Strady : Scrap it later, these stats will be put in a datatable
	UPROPERTY(Config, EditDefaultsOnly, BlueprintReadOnly, Category="Rate", meta=(ToolTip="Weighted probability per room type. Higher values increase spawn chance"))
	TMap<EWagonType, float> RoomTypeRate;
	
	static const UCA_RunGeneratorSettings& Get() { return *GetDefault<UCA_RunGeneratorSettings>(); }
};
