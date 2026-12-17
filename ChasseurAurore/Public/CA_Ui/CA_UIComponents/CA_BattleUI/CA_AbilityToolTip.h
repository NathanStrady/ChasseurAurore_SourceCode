// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_Tooltip.h"
#include "CA_AbilityTooltip.generated.h"

class UImage;
class UCA_AbilityVM;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_AbilityTooltip : public UCA_Tooltip
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void SetAbilityVM(UCA_AbilityVM* AbilityViewModel);
	
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void UpdateAbilityToolTip();
	
protected:
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> AbilityIcon;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> AbilityRangeImage;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> AbilityDescriptionText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> AbilityNameText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> AbilityCostText;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> AbilityDamageText;
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UCA_AbilityVM> AbilityVM;
};
