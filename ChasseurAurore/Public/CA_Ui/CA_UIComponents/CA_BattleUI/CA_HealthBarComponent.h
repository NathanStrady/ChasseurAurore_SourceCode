// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CA_HealthBarComponent.generated.h"

class UCommonTextBlock;
class UProgressBar;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_HealthBarComponent : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, Category = HealthBarComponent)
	void SetHealthPercentage(float HealthPercentage);
	
	UFUNCTION(BlueprintCallable, Category = HealthBarComponent)
	void SetHealth(FText NewHealthText);
	
protected:
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> HealthTextBlock;
	
private:
};
