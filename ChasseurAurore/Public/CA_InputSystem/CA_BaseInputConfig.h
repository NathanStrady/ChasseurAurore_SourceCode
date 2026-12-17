// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "CA_BaseInputConfig.generated.h"


class UInputAction;

/**
 * Association between an input action and a gameplay tag.
 * One entry of UCA_BaseInputConfig.
 */
USTRUCT(BlueprintType)
struct FBaseInputAction
{
	GENERATED_BODY()
	
public:
	/** Enhanced Input action triggered by the player. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	TObjectPtr<const UInputAction> InputAction = nullptr;
    
	/** Gameplay tag used to look up this action from code (ex: CA_InputTags::InputTag_GridInteraction_Confirm). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	FGameplayTag InputTag;
};

/**
 * Data asset mapping gameplay tags to input actions.
 * Used by UCA_BaseInputComponent::BindNativeAction so native code can bind inputs by tag
 * instead of hard referencing UInputAction assets.
 */
UCLASS(DisplayName="Base Input Config", meta=(ToolTip="Data asset mapping gameplay tags to input actions."))
class CHASSEURAURORE_API UCA_BaseInputConfig : public UDataAsset
{
	GENERATED_BODY()
	
	
public:
	/** All tag -> input action entries of this config. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta=(ToolTip="All tag -> input action entries of this config."))
	TArray<FBaseInputAction> BaseInputActions;
    
	/**
	 * Finds the input action associated with a tag.
	 *
	 * @param InputTag Gameplay tag to look up in BaseInputActions.
	 * @return The matching input action, or nullptr if no entry uses this tag.
	 */
	const UInputAction* FindNativeInputActionByTag(const FGameplayTag& InputTag) const;
};
