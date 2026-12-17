// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_BattleSystem/CA_Battler/CA_Monster.h"
#include "CA_MonsterDisplayTurnUI.generated.h"

class UCommonTextBlock;
/**
 * A widget component that will display the number of turn left before the enemy action
 */
UCLASS()
class CHASSEURAURORE_API UCA_MonsterDisplayTurnUI : public UCommonActivatableWidget
{
	GENERATED_BODY()

public:

protected:
	virtual void NativeDestruct() override;
	
	UPROPERTY(EditDefaultsOnly)
	TObjectPtr<UCommonTextBlock> CountdownTextBlock;
	
	UPROPERTY(EditDefaultsOnly, Category = "Countdown")
	FSlateBrush CountdownBrush;

private:

};
