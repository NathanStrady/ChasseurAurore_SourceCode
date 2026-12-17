// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "CA_BattlerButton.generated.h"

class UCA_BattlerDefinition;
class UCommonLazyImage;


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBattlerButtonClickedSignature, UCA_BattlerButton*, BattlerButtonSelected);

UCLASS()
class CHASSEURAURORE_API UCA_BattlerButton : public UCommonButtonBase
{
	GENERATED_BODY()
	
	friend class UCA_BattlerButtonList;
public:
	UCA_BattlerButton();
	
	UPROPERTY(BlueprintAssignable)
	FOnBattlerButtonClickedSignature OnBattlerButtonClicked;

protected:
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UCommonLazyImage> BattlerButton_Image;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere, Category="Battler")
	TObjectPtr<const UCA_BattlerDefinition> BattlerDefinition;
	
	virtual void NativePreConstruct() override;
};
