// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_AbilitySystemComponent/CA_BaseAbilitySystemComponent.h"

UCA_BaseAbilitySystemComponent::UCA_BaseAbilitySystemComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
}


