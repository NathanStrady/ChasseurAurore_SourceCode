// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CA_BattleDefinition.generated.h"

class UCA_BattlePhase_ConductorSettings;

/**
 * Static definition of a battler that is never modified at runtime.
 */
UCLASS(BlueprintType, Const)
class CHASSEURAURORE_API UCA_BattleDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Contchouctor")
	TObjectPtr<UCA_BattlePhase_ConductorSettings> ContchouctorSettings;
};

