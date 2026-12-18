// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "GameCueSettings.generated.h"


class UGameCue_Static;

UCLASS(Config = GameCue, DefaultConfig, Experimental)
class TURNBASEDBATTLESYSTEM_API UGameCueSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UGameCueSettings(const FObjectInitializer& ObjectInitializer);
	
	UPROPERTY(Config, EditAnywhere)
	TArray<TSoftClassPtr<UGameCue_Static>> Cues;
};
