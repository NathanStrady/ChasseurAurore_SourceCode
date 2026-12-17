// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonTabListWidgetBase.h"
#include "CA_TabList.generated.h"

class UCommonButtonBase;
class UHorizontalBox;
class UCommonActionWidget;

UCLASS()
class CHASSEURAURORE_API UCA_TabList : public UCommonTabListWidgetBase
{
	GENERATED_BODY()
	
	protected:
	
	UPROPERTY(meta = (BindWidget))
	UCommonActionWidget* TabRight;
	UPROPERTY(meta = (BindWidget))
	UCommonActionWidget* TabLeft;
	UPROPERTY(meta = (BindWidget))
	UHorizontalBox* Container;
	
	virtual void HandleTabCreation_Implementation(FName TabNameID, UCommonButtonBase* TabButton) override;
	virtual void HandleTabRemoval_Implementation(FName TabNameID, UCommonButtonBase* TabButton) override;
};
