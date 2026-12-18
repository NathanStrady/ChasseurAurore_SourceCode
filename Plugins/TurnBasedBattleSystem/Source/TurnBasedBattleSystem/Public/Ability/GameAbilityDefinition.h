// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "GameAbilityDefinition.generated.h"

class UCA_GameAbility;
class UGameAbilityFragment;

UCLASS()
class TURNBASEDBATTLESYSTEM_API UGameAbilityDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability Definition | Class")
	TSubclassOf<UCA_GameAbility> AbilityClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability Definition | Description")
	FText AbilityName;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability Definition | Description")
	FText AbilityDescription;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability Definition | Description")
	TObjectPtr<UTexture2D> AbilityIcon = nullptr;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="Ability Definition | Ability Fragments")
	TArray<TObjectPtr<UGameAbilityFragment>> Fragments;

	UFUNCTION(BlueprintPure, Category="Ability Fragments", meta=(DeterminesOutputType="FragmentClass"))
	const UGameAbilityFragment* FindFragmentByClass(const TSubclassOf<UGameAbilityFragment> FragmentClass) const;

	template <typename T>
	const T* FindFragment() const
	{
		return Cast<T>(FindFragmentByClass(T::StaticClass()));
	}

	bool HasFragment(const TSubclassOf<UGameAbilityFragment> FragmentClass) const { return FindFragmentByClass(FragmentClass) != nullptr; }
};
