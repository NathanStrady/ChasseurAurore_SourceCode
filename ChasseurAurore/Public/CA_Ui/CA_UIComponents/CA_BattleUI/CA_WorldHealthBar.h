// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CA_WorldHealthBar.generated.h"

class UProgressBar;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_WorldHealthBar : public UCommonUserWidget
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintPure, Category = HealthBar)
	float GetCurrentHealth() const { return CurrentHealth; };
	
	UFUNCTION(BlueprintCallable, Category = HealthBar)
	void SetCurrentHealth(float NewHealth);
	
	UFUNCTION(BlueprintPure, Category = HealthBar)
	float GetMaxHealth() const { return MaxHealth; };
	
	UFUNCTION(BlueprintCallable, Category = HealthBar)
	void SetMaxHealth(float NewMaxHealth);
	
	UFUNCTION(BlueprintCallable, Category = HealthBar)
	float GetHealthBarPercent() const;
	
protected:
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	
	void UpdateHealthBar();
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UProgressBar> HealthBar;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HealthBar")
	float CurrentHealth = 0.0f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HealthBar")
	float MaxHealth = 0.0f;
};
