// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CA_BattlerButtonList.generated.h"

class UHorizontalBox;
class UCA_BattlerDefinition;
class UCA_BattlerButton;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBattlerSelectedSignature, const UCA_BattlerDefinition*, BattlerDefinition);

UCLASS()
class CHASSEURAURORE_API UCA_BattlerButtonList : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable)
	FOnBattlerSelectedSignature OnBattlerSelected;
	
	UFUNCTION(BlueprintCallable, Category="Battler | UI | Debug")
	void AddBattler(UCA_BattlerDefinition* Definition);

	UFUNCTION(BlueprintCallable, Category="Battler | UI | Debug")
	void RemoveBattler(const UCA_BattlerDefinition* Definition);
	
	UFUNCTION(BlueprintCallable, Category="Battler | UI | Debug")
	void Rebuild();
	
	UFUNCTION(BlueprintCallable, Category="Battler | UI | Debug")
	void SelectButton(UCA_BattlerButton* Button);

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UHorizontalBox> ButtonBattlerContainer;

	UPROPERTY(EditDefaultsOnly, Category="Battler")
	TSubclassOf<UCA_BattlerButton> ButtonClass;
	
	UPROPERTY(EditAnywhere, Category="Battler")
	TArray<TObjectPtr<UCA_BattlerDefinition>> InitialBattlers;
	
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
private:
	UFUNCTION()
	void HandleButtonClicked(UCA_BattlerButton* BattlerButtonSelected);
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<UCA_BattlerButton>> Buttons;
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_BattlerButton> SelectedButton;
};
