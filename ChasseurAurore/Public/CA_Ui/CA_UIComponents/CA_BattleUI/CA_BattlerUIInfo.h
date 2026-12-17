// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Ui/CA_Foundation/CA_BaseBorderInfo.h"
#include "CA_BattlerUIInfo.generated.h"

class UCA_HealthBarComponent;
class UCommonTextBlock;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_BattlerUIInfo : public UCA_BaseBorderInfo
{
	GENERATED_BODY()
	
public:
	
protected:
	
	UPROPERTY()
	TObjectPtr<UCommonTextBlock> BattlerName;
	
	UPROPERTY()
	TObjectPtr<UTexture2D> BattlerIcon;
	
	UPROPERTY()
	TObjectPtr<UCA_HealthBarComponent> BattlerHealthBar;
	
private:
};
