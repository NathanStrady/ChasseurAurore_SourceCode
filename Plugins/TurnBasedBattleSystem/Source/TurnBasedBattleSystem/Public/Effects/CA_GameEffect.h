// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameEffectModifier.h"
#include "GameEffectTypes.h"
#include "GameplayTagContainer.h"
#include "TurnEffectActivationPolicy.h"
#include "Attributes/GameAttribute.h"
#include "CA_GameEffect.generated.h"

class UGameEffectComponent;
class UCA_AbilitySystemComponent;
struct FGameAttribute;
enum EDurationPolicy : uint8;
enum ETurnEffectActivationPolicy : uint8;


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FApplyEffectSignature);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FEndEffectSignature);

// TODO : Rework the code for having spec and handle type of data. Do not pass any uobject effects directly to the ASC.
UCLASS(DefaultToInstanced, Blueprintable)
class TURNBASEDBATTLESYSTEM_API UCA_GameEffect : public UObject
{
	GENERATED_BODY()

public:
	UCA_GameEffect(const FObjectInitializer& ObjectInitializer);
	
	UPROPERTY(Transient, meta=(DeprecatedProperty))
	TObjectPtr<UCA_AbilitySystemComponent> TargetComponent;
	
	UPROPERTY(EditAnywhere, Category="Modifier")
	FGameEffectModifier Modifier;
	
	UPROPERTY(EditAnywhere, Category="Effect", meta=(DisplayName="Duration Policy"))
	TEnumAsByte<EDurationPolicy> DurationPolicy = EDurationPolicy::Instant;
	
	UPROPERTY(EditAnywhere, Category="Effect", meta=(DisplayName="Duration Count", ClampMin=1,
		EditCondition="DurationPolicy == EDurationPolicy::Turns", EditConditionHides, ToolTip="Number of turns the effect last."))
	int32 TurnDurationMagnitude = 1;
	
	UPROPERTY(EditAnywhere, Category="Effect", meta=(DisplayName="Duration Count", ClampMin=1,
	EditCondition="DurationPolicy == EDurationPolicy::Turns || DurationPolicy == EDurationPolicy::Infinite", EditConditionHides, ToolTip="Number of turns the effect last."))
	TEnumAsByte<ETurnEffectActivationPolicy> TurnActivationPolicy = OnTurnStart;
	
	UPROPERTY(EditAnywhere, Instanced, Category = "Effect|Components")
	TArray<TObjectPtr<UGameEffectComponent>> Components;

	
	/** Tags added to the target while the effect is active (State.*, Status.*). Ignored for Instant effects. */
	UPROPERTY(EditAnywhere, Category="Effect", meta=(DisplayName="Granted Tags"))
	FGameplayTagContainer GrantedTag;

	/** The effect cannot be applied if the target owns ANY of these tags (immunity, already stunned...). */
	UPROPERTY(EditAnywhere, Category="Effect", meta=(DisplayName="Application Blocked Tags"))
	FGameplayTagContainer ApplicationBlockedTags;

	/** Ability tags blocked on the target while the effect is active (Silence, Stun...). */
	UPROPERTY(EditAnywhere, Category="Effect", meta=(DisplayName="Blocked Ability Tags"))
	FGameplayTagContainer BlockedAbilityTags;
	
	bool CanApplyTo(const UCA_AbilitySystemComponent* Target) const;
	float CalculateModifier(float OldValue) const;
};
