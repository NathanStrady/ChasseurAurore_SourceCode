// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_BaseBorderInfo.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_AbilityButton.h"
#include "CA_BattlerAbilitiesUI.generated.h"

class UCA_AbilityVM;
class UHorizontalBox;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_BattlerAbilitiesUI : public UCA_BaseBorderInfo
{
	GENERATED_BODY()
	
public:

	UFUNCTION(BlueprintCallable)
	UHorizontalBox* GetHBoxSkills() const {return HBoxSkills;};
	
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void SetAbilities(const TArray<UCA_AbilityVM*>& Abilities);
	void HandleAbilityHovered(UCA_AbilityVM* AbilityVM, bool bHovered);
	
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void ClearAbilityButtons();
	
	UFUNCTION(BlueprintPure, Category = "Skill")
	TArray<UCA_AbilityButton*> GetAbilitiesButtons() const {return AbilityButtons;}

	FOnAbilityHovered OnAbilityHoveredSignature;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUD")
	TArray<UCA_AbilityButton*> AbilityButtons = {};
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UHorizontalBox> HBoxSkills = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Skill")
	TSubclassOf<UCA_AbilityButton> SkillButtonWidget = nullptr;

private:
};