// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/GameAbilityTask/GameAbilityTask.h"

UGameAbilityTask::UGameAbilityTask(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UGameAbilityTask::SetAbility(UCA_GameAbility* InAbility)
{
	Ability = InAbility;
}

void UGameAbilityTask::SetAbilitySystemComponent(UCA_AbilitySystemComponent* InAbilitySystemComponent)
{
	AbilitySystemComponent = InAbilitySystemComponent;
}


void UGameAbilityTask::OnDestroy(bool bInOwnerFinished)
{
	Ability = nullptr;
	AbilitySystemComponent = nullptr; 
	Super::OnDestroy(bInOwnerFinished);
}
