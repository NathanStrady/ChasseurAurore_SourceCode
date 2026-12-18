// Fill out your copyright notice in the Description page of Project Settings.


#include "Attributes/CA_GameAttributeSet.h"
#include "GameFramework/Actor.h"
#include "Components/CA_AbilitySystemComponent.h"

UCA_GameAttributeSet::UCA_GameAttributeSet(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

UCA_AbilitySystemComponent* UCA_GameAttributeSet::GetOwningAbilitySystemComponent() const
{
	return GetTypedOuter<UCA_AbilitySystemComponent>();
}

AActor* UCA_GameAttributeSet::GetOwningActor() const
{
	return GetTypedOuter<AActor>();
}


