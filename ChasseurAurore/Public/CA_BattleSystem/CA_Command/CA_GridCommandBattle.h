// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Command/GridCommandBase.h"
#include "CA_GridCommandBattle.generated.h"

class UCA_Battle;
class ACA_Battler;

UCLASS(Abstract)
class CHASSEURAURORE_API UCA_GridCommandBattle : public UGridCommandBase
{
	GENERATED_BODY()

public:
	void SetBattleContext(UCA_Battle* InBattle, ACA_Battler* InBattler);

protected:
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<UCA_Battle> Battle;

	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<ACA_Battler> Battler;
};
