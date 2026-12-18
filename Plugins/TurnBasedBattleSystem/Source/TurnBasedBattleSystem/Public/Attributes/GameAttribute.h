// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_GameAttributeSet.h"
#include "GameAttributeStat.h"
#include "GameAttribute.generated.h"

USTRUCT(BlueprintType)
struct TURNBASEDBATTLESYSTEM_API FGameAttribute
{
	GENERATED_USTRUCT_BODY()
	
	FGameAttribute(FProperty* NewProperty)
	{
		SetProperty(NewProperty);
	}
	
	FGameAttribute(){}
	
	static void GetAllAttributeProperties(TArray<FProperty*>& OutProperties, FString FilterMetaStr, bool bUseEditorOnlyData = true);
	
public:
	UPROPERTY(Category=TurnBasedAttribute, EditAnywhere)
	FString AttributeName; 
	
	bool IsValid() const
	{
		return Attribute.Get() != nullptr;
	}
	
	FProperty* GetProperty() const
	{
		return Attribute.Get();
	}
	
	UClass* GetAttributeSetClass() const
	{
		check(Attribute.Get())
		return CastChecked<UClass>(Attribute->GetOwner<UObject>());
	}
	
	FGameAttributeStat* GetGameAttributeStat(UCA_GameAttributeSet* Src) const;
	const FGameAttributeStat* GetGameAttributeStat(const UCA_GameAttributeSet* Src) const;
	float GetGameAttributeStatValue(const UCA_GameAttributeSet* Src) const;
	void SetGameAttributeStatValue(const float& NewValue, UCA_GameAttributeSet* Dest) const;
	void SetProperty(FProperty* NewProperty);

private:
	friend class FGameAttributePropertyDetails;
	
	UPROPERTY(Category=TurnBasedAttribute, EditAnywhere)
	TFieldPath<FProperty> Attribute; 
	
	UPROPERTY(Category=TurnBasedAttribute, VisibleAnywhere)
	TObjectPtr<UStruct> AttributeOwner;
};