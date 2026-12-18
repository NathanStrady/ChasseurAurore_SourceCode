// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "BaseAbilitySet.generated.h"

class UGameAbilityDefinition;
class UCA_AbilitySystemComponent;
class UCA_GameAbility;

USTRUCT(BlueprintType)
struct FBaseAbilitySet_GameAbility
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<UGameAbilityDefinition> Definition = nullptr;
};

UCLASS()
class TURNBASEDBATTLESYSTEM_API UBaseAbilitySet : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	void GiveToAbilitySystem(UCA_AbilitySystemComponent* ASC) const;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Game Abilities")
	TArray<FBaseAbilitySet_GameAbility> GrantedGameAbilities;
};
