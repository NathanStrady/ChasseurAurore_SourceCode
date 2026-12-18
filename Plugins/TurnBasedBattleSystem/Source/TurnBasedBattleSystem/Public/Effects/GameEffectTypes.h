// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameEffectTypes.generated.h"

class UCA_AbilitySystemComponent;
class UCA_GameEffect;
struct FGameEffectSpec;

UENUM(BlueprintType)
enum EDurationPolicy : uint8
{
	Instant  UMETA(DisplayName = "Instant", ToolTip = "Applied once, immediately. The effect leaves no lingering state."),
	Turns UMETA(DisplayName = "For Turns", ToolTip = "Lasts a set number of turns. Ticks once per turn (by default, at the end of the turn), then expires."),
	Infinite UMETA(DisplayName = "Infinite", ToolTip = "Never expires on its own. Ticks once per turn (by default, at the end of the turn) until explicitly removed."),
};

USTRUCT(BlueprintType)
struct FGameEffectSpec
{
	GENERATED_USTRUCT_BODY();

public:
	FGameEffectSpec() = default;
	FGameEffectSpec(const UCA_GameEffect* InEffectCDO, UCA_AbilitySystemComponent* InInstigator, UObject* InSourceObject);
	
	UPROPERTY(BlueprintReadOnly)
	TObjectPtr<const UCA_GameEffect> EffectCDO;
	
	UPROPERTY(BlueprintReadOnly, Category = "Effect")
	TWeakObjectPtr<UCA_AbilitySystemComponent> Instigator;
	
	UPROPERTY(BlueprintReadOnly)
	TWeakObjectPtr<const UObject> SourceObject;
	
	UPROPERTY(BlueprintReadWrite, Category = "Effect")
	int32 DurationTurns = 0;
	
	bool IsValid() const
	{
		return EffectCDO != nullptr;
	}
	
	const UCA_GameEffect* GetEffectDef() const
	{
		return EffectCDO;
	}
};

USTRUCT(BlueprintType)
struct FGameEffectHandle
{
	GENERATED_USTRUCT_BODY();
	
	TSharedPtr<FGameEffectSpec> Data;

	bool IsValid() const
	{
		return Data.IsValid() && Data->IsValid();
	}

	void Clear()
	{
		Data.Reset();
	}

	bool operator==(const FGameEffectHandle& Other) const
	{
		return Data == Other.Data;
	}
};



USTRUCT(BlueprintType)
struct FActiveGameEffectHandle
{
	GENERATED_USTRUCT_BODY();

	UPROPERTY(BlueprintReadOnly)
	int32 Id = INDEX_NONE;

	bool IsValid() const { return Id != INDEX_NONE; }
	void Clear() { Id = INDEX_NONE; }
	bool operator==(const FActiveGameEffectHandle& Other) const { return Id == Other.Id; }
};

USTRUCT(BlueprintType)
struct FActiveGameEffectSpec
{
	GENERATED_USTRUCT_BODY();
	
	FActiveGameEffectSpec() = default;
	
	UPROPERTY()
	FActiveGameEffectHandle Handle;
	
	UPROPERTY()
	FGameEffectSpec Spec;
	
	int32 TurnsRemaining = 0;
	int32 GetTurnRemaining() const { return TurnsRemaining; }
	bool TickTurn();
	bool IsFromSource(const UObject* Source) const { return Source && Spec.SourceObject.Get() == Source; }
	
};