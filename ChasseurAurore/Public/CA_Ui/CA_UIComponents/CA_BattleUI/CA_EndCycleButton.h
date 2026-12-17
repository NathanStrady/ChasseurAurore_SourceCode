// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "CA_EndCycleButton.generated.h"

class UCA_BattleManager;
class UCA_BattlerSelectionComponent;
enum class ECA_InputPhase : uint8;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_EndCycleButton : public UCA_CustomButton
{
	GENERATED_BODY()
	
public:
	void BindToBattleManager(UCA_BattleManager* InBattleManager);
	void Unbind();

protected:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	virtual void NativeOnClicked() override;

private:
	UFUNCTION() // required: the manager's delegate is dynamic
	void HandleCanEndCycleChanged(bool bCanEndCycle);

	void HandleInputPhaseChanged(ECA_InputPhase NewPhase);
	void RefreshEnabled();

	TWeakObjectPtr<UCA_BattleManager> BattleManager;
	TWeakObjectPtr<UCA_BattlerSelectionComponent> SelectionComponent;
	FDelegateHandle InputPhaseHandle;
};
