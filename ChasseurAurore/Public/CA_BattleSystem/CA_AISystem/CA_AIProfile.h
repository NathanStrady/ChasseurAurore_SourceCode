// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CA_AIProfile.generated.h"

struct FCA_AIActionScorer;
class UCA_AIConsideration;
class UCA_GameAbility;

/**
 * 
 */

UCLASS(BlueprintType)
class CHASSEURAURORE_API UCA_AIProfile : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditAnywhere)
	TArray<FCA_AIActionScorer> Scorers;
	
	UPROPERTY(EditAnywhere)
	float MinScoreToAct = 0.05f;
};
