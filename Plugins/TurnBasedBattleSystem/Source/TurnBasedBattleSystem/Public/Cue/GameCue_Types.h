// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameCue_Types.generated.h"

USTRUCT(BlueprintType)
struct FGameCueParams
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintReadWrite) 
	FVector Location = FVector::ZeroVector;
	
	UPROPERTY(BlueprintReadWrite) 
	FRotator Rotation = FRotator::ZeroRotator;
	
	UPROPERTY(BlueprintReadWrite) 
	TObjectPtr<AActor> Instigator;
};

UENUM(BlueprintType)
enum class EGameCueEvent : uint8
{
	OnActive,
	WhileActive,
	Executed,
	Removed
};