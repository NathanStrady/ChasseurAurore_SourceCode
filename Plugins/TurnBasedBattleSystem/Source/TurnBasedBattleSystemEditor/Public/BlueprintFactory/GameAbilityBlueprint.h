// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/Blueprint.h"
#include "GameAbilityBlueprint.generated.h"

/**
 * 
 */
UCLASS(BlueprintType, MinimalAPI)
class UGameAbilityBlueprint : public UBlueprint
{
	GENERATED_BODY()
	
public:
	
#if WITH_EDITOR 
	virtual bool SupportedByDefaultBlueprintFactory() const override { return false; }
	
	static TURNBASEDBATTLESYSTEMEDITOR_API UGameAbilityBlueprint* FindRootGameAbilityBlueprint(UGameAbilityBlueprint* DerivedBlueprint);
#endif
	
	
	
};
