// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "CA_EndBattlerTurnButton.generated.h"

class ACA_Battler;
class UCA_BattlerSelectionComponent;
class UCA_BattleManager;
enum class ECA_InputPhase : uint8;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_EndBattlerTurnButton : public UCA_CustomButton
{
	GENERATED_BODY()
	
public:
	void BindToBattleManager(UCA_BattleManager* InBattleManager);
	void Unbind();

	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
protected:
	virtual void NativeOnClicked() override;

private:
	UFUNCTION()
	void HandleCanEndCycleChanged(bool bCanEndCycle);
	
	void HandleInputPhaseChanged(ECA_InputPhase NewPhase);
	void HandleSelectedBattlerChanged(ACA_Battler* OldBattler, ACA_Battler* NewBattler);
	void RefreshEnabled();

	TWeakObjectPtr<UCA_BattleManager> BattleManager;
	TWeakObjectPtr<UCA_BattlerSelectionComponent> SelectionComponent;
	FDelegateHandle InputPhaseHandle;
	FDelegateHandle SelectedBattlerHandle;
};
