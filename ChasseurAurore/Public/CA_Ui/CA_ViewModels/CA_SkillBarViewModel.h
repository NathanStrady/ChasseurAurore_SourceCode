// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "CA_SkillBarViewModel.generated.h"

class UCA_AbilitySystemComponent;
class UCA_AbilityVM;
class ACA_Battler;
/**
 * 
 */
UCLASS(BlueprintType)
class CHASSEURAURORE_API UCA_SkillBarViewModel : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "SkillBar")
	void InitializeWithBattler(ACA_Battler* Battler);
	
	UPROPERTY(BlueprintReadOnly, FieldNotify, Category = "SkillBar")
	TArray<TObjectPtr<UCA_AbilityVM>> Abilities;
	
private:
	UFUNCTION()
	void RebuildAbilities();
	
	UPROPERTY() TObjectPtr<UCA_AbilitySystemComponent> ASC;
};
