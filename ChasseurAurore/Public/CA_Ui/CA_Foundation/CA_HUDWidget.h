// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_HUDWidget.generated.h"

class UCA_EndBattlerTurnButton;
class UCA_EndCycleButton;
class UCA_AbilityVM;
class UCA_AbilityTooltip;
class UCA_BattlerUIInfo;
class UCA_BattlerAbilitiesUI;
class UCA_TrainMovementUI;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_HUDWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UCA_BattlerAbilitiesUI* GetBattlerAbilitiesUI() const { return BattlerAbilitiesUI; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UCA_BattlerUIInfo* GetBattlerUIInfo() const { return BattlerUIInfo; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UCA_AbilityTooltip* GetAbilityTooltip() const { return AbilityTooltip; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UWidgetAnimation* GetRevealBattlerUI() const { return RevealBattlerUI; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UWidgetAnimation* GetHideBattlerUI() const { return HideBattlerUI; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UCA_TrainMovementUI* GetTrainMovementUI() const { return TrainMovementUI; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UCA_EndCycleButton* GetEndCycleButton() const { return EndCycleButton; }
	
	UFUNCTION(BlueprintPure, Category = "HUD")
	UCA_EndBattlerTurnButton* GetEndBattlerTurnButton() const { return EndBattlerTurnButton; }
protected:
	virtual void NativeConstruct() override;
	virtual void NativeOnInitialized() override;
	virtual void NativeDestruct() override;
	
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (BindWidget))
	TObjectPtr<UCA_BattlerUIInfo> BattlerUIInfo = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (BindWidget))
	TObjectPtr<UCA_BattlerAbilitiesUI> BattlerAbilitiesUI = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (BindWidget))
	TObjectPtr<UCA_AbilityTooltip> AbilityTooltip = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (BindWidget))
	TObjectPtr<UCA_TrainMovementUI> TrainMovementUI = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (BindWidget))
	TObjectPtr<UCA_EndCycleButton> EndCycleButton = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD", meta = (BindWidget))
	TObjectPtr<UCA_EndBattlerTurnButton> EndBattlerTurnButton = nullptr;
	
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> RevealBattlerUI;
	
	UPROPERTY(Transient, meta = (BindWidgetAnim))
	TObjectPtr<UWidgetAnimation> HideBattlerUI;
	
	void OnAbilityHoverChanged(UCA_AbilityVM* AbilityVM, bool bHovered);
};
