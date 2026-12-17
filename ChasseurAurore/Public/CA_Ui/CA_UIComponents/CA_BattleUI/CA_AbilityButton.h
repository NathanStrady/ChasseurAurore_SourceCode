// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "CA_AbilityButton.generated.h"

enum class ECA_InputPhase : uint8;
class UCA_BattlerSelectionComponent;
class UImage;
class UCA_AbilityVM;
class UGridActionBase;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnAbilityHovered, UCA_AbilityVM*, bool);

UCLASS()
class CHASSEURAURORE_API UCA_AbilityButton : public UCA_CustomButton
{
	GENERATED_BODY()
	
	UCA_AbilityButton(const FObjectInitializer& ObjectInitializer);
	
public:
	
	UFUNCTION(BlueprintCallable, Category = "Skill")
	void SetAbilityVM(UCA_AbilityVM* AbilityViewModel);
	
	FOnAbilityHovered OnAbilityHoveredSignature;
	
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
protected:
	
	virtual void NativeOnHovered() override;
	virtual void NativeOnUnhovered() override;
	virtual void NativeOnSelected(bool bBroadcast) override;
	virtual void NativeOnDeselected(bool bBroadcast) override;
	
	UFUNCTION(BlueprintPure, Category="Grid | Action")
	bool IsMyAbilitySelected() const;

	UPROPERTY(Transient, BlueprintReadOnly)
	TObjectPtr<UCA_BattlerSelectionComponent> SelectionComponent;
	
	UPROPERTY(BlueprintReadOnly, meta = (BindWidget))
	TObjectPtr<UImage> IMG_Icon;
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UCA_AbilityVM> AbilityVM = nullptr;
	
	UFUNCTION() 
	void InternalInputPhaseChanged(ECA_InputPhase NewPhase);
};