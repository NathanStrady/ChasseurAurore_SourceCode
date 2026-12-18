// Fill out your copyright notice in the Description page of Project Settings.


#include "Effects/GameEffectComponent/GameEffectComponent.h"

UGameEffectComponent::UGameEffectComponent()
{
}

UCA_GameEffect* UGameEffectComponent::GetOwner() const
{
	return GetTypedOuter<UCA_GameEffect>();
}
