// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTask.h"
#include "Ability/CA_GameAbility.h"
#include "GameAbilityTask.generated.h"

class UCA_GameAbility;
class UCA_AbilitySystemComponent;

UCLASS(Abstract)
class TURNBASEDBATTLESYSTEM_API UGameAbilityTask : public UGameplayTask
{
	GENERATED_BODY()
	
	friend class UCA_AbilitySystemComponent;
	
public:
	UGameAbilityTask(const FObjectInitializer& ObjectInitializer);
	
	UFUNCTION(BlueprintCallable)
	void SetAbility(UCA_GameAbility* InAbility);
	
	UFUNCTION(BlueprintCallable)
	void SetAbilitySystemComponent(UCA_AbilitySystemComponent* InAbilitySystemComponent);
	
	template<class T>
	static T* NewAbilityTask(UCA_GameAbility* InAbility, FName InstanceName = FName())
	{
		static_assert(TIsDerivedFrom<T, UGameAbilityTask>::IsDerived, "NewAbilityTask(): T must derive from UGameAbilityTask");
		checkf(InAbility, TEXT("NewAbilityTask(): InAbility is invalid."))
		
		T* AbilityTask = NewObject<T>();
		AbilityTask->InitTask(*InAbility, InAbility->GetGameplayTaskDefaultPriority());
		AbilityTask->InstanceName = InstanceName;
		return AbilityTask;
	}
	
protected:
	UPROPERTY(Transient)
	TObjectPtr<UCA_GameAbility> Ability; 
	
	UPROPERTY(Transient)
	TWeakObjectPtr<UCA_AbilitySystemComponent> AbilitySystemComponent;
	
	virtual void OnDestroy(bool bInOwnerFinished) override;
	
};
