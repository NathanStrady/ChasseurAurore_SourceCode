// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GameEffectComponent.generated.h"


class UCA_GameEffect;

UCLASS(Abstract, Const, DefaultToInstanced, EditInlineNew, CollapseCategories, MinimalAPI)
class UGameEffectComponent : public UObject
{
	GENERATED_BODY()
	
public:
	TURNBASEDBATTLESYSTEM_API UGameEffectComponent();
	
	TURNBASEDBATTLESYSTEM_API UCA_GameEffect* GetOwner() const ;
	
	virtual bool OnActiveGameEffectAdded() const { return true; }
	
	virtual bool OnActiveGameEffectRemoved() const { return true; }
	
	virtual void OnGameEffectApplied() const {}
	
	virtual void OnGameEffectExecuted() const {}
	
	virtual void OnGameEffectChanged() const {}
};
