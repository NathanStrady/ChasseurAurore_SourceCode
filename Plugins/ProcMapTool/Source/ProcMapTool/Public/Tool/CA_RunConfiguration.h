// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CA_RunConfiguration.generated.h"

class UCA_RunGeneration;
class UCARunGeneration;

UCLASS(DisplayName = "Run Configuration")
class PROCMAPTOOL_API UCA_RunConfiguration : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, Instanced, Category="Configuration")
	UCA_RunGeneration* RunGeneration;
	
};
