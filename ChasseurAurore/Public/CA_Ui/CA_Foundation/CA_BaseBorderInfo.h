// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_BaseBorderInfo.generated.h"

class UCommonBorder;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_BaseBorderInfo : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonBorder> Border;
	
private:
};
