// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_GameAttributeSet.generated.h"

#pragma region attribute_accessors
#define CA_ATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
    static FProperty* Get##PropertyName##Property() \
    { \
        static FProperty* Prop = FindFieldChecked<FProperty>(ClassName::StaticClass(), GET_MEMBER_NAME_CHECKED(ClassName, PropertyName)); \
        return Prop; \
    }

#define CA_GAME_ATTRIBUTE_VALUE_GETTER(PropertyName) \
    FORCEINLINE float Get##PropertyName() const { return PropertyName.GetCurrentValue(); }

#define CA_GAME_ATTRIBUTE_VALUE_SETTER(PropertyName) \
    FORCEINLINE void Set##PropertyName(float NewValue) { PropertyName.SetCurrentValue(NewValue); }

#define CA_GAME_ATTRIBUTE_VALUE_INITTER(PropertyName) \
    FORCEINLINE void Init##PropertyName(float NewValue) { PropertyName.SetBaseValue(NewValue); PropertyName.SetCurrentValue(NewValue); }

#define CA_GAME_ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
    CA_ATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
    CA_GAME_ATTRIBUTE_VALUE_GETTER(PropertyName) \
    CA_GAME_ATTRIBUTE_VALUE_SETTER(PropertyName) \
    CA_GAME_ATTRIBUTE_VALUE_INITTER(PropertyName)
#pragma endregion


class UCA_AbilitySystemComponent;

UCLASS(DefaultToInstanced, Blueprintable)
class TURNBASEDBATTLESYSTEM_API UCA_GameAttributeSet : public UObject
{
	GENERATED_BODY()
    
public:
	UCA_GameAttributeSet(const FObjectInitializer& ObjectInitializer);
    
public:
	UCA_AbilitySystemComponent* GetOwningAbilitySystemComponent() const;
	AActor* GetOwningActor() const;
    
};