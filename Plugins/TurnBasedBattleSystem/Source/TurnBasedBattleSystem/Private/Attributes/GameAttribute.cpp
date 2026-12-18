// Fill out your copyright notice in the Description page of Project Settings.


#include "Attributes/GameAttribute.h"
#include "Utils/TurnBasedBattleSystemLogs.h"
#include "UObject/UObjectIterator.h"

void FGameAttribute::GetAllAttributeProperties(TArray<FProperty*>& OutProperties, const FString FilterMetaStr, bool bUseEditorOnlyData)
{
	for (TObjectIterator<UClass> It; It; ++It)
	{
		UClass* Class = *It;
		if (Class->IsChildOf(UCA_GameAttributeSet::StaticClass()))
		{
			if (bUseEditorOnlyData)
			{
				#if WITH_EDITOR
				if (Class->HasMetaData(TEXT("HideInDetailsView")))
				{
					continue;
				}
				#endif
			}
		
		
			for (TFieldIterator<FProperty> PropIt(Class, EFieldIteratorFlags::ExcludeSuper); PropIt; ++PropIt)
			{
				FProperty* Property = *PropIt;
			
				if (bUseEditorOnlyData)
				{
					#if WITH_EDITOR
					if (!FilterMetaStr.IsEmpty() && Property->HasMetaData(*FilterMetaStr))
					{
						continue;
					}
			
					if (Property->HasMetaData(TEXT("HideInDetailsView")))
					{
						continue;
					}
					#endif
				}

				OutProperties.Add(Property);
			}
		}
	}
}


FGameAttributeStat* FGameAttribute::GetGameAttributeStat(UCA_GameAttributeSet* Src) const
{
	if (!Src)
	{
		UE_LOG(LogGameAttribute, Warning, TEXT("FGameAttribute::GetGameAttributeStat(): Src is null"));
		return nullptr;
	}
	
	const FStructProperty* StructProp = CastField<FStructProperty>(Attribute.Get());
	if (!StructProp)
	{
		UE_LOG(LogGameAttribute, Error, TEXT("Attribute '%s' can't be resolved (renamed or removed?)"), *AttributeName);
		return nullptr;
	}
	
	if (!ensureMsgf(StructProp->Struct == FGameAttributeStat::StaticStruct(),
		TEXT("Attribute '%s' is not a FGameAttributeStat"), *AttributeName))
	{
		return nullptr;
	}
	
	const UClass* OwnerClass = StructProp->GetOwnerClass();
	if (!OwnerClass || !Src->IsA(OwnerClass))
	{
		return nullptr;
	}
	
	return StructProp->ContainerPtrToValuePtr<FGameAttributeStat>(Src);
}

const FGameAttributeStat* FGameAttribute::GetGameAttributeStat(const UCA_GameAttributeSet* Src) const
{
	if (!Src)
	{
		UE_LOG(LogGameAttribute, Warning, TEXT("FGameAttribute::GetGameAttributeStat(): Src is null"));
		return nullptr;
	}
	
	const FStructProperty* StructProp = CastField<FStructProperty>(Attribute.Get());
	if (!StructProp)
	{
		UE_LOG(LogGameAttribute, Error, TEXT("Attribute '%s' can't be resolved (renamed or removed?)"), *AttributeName);
		return nullptr;
	}
	
	if (!ensureMsgf(StructProp->Struct == FGameAttributeStat::StaticStruct(),
		TEXT("Attribute '%s' is not a FGameAttributeStat"), *AttributeName))
	{
		return nullptr;
	}
	
	const UClass* OwnerClass = StructProp->GetOwnerClass();
	if (!OwnerClass || !Src->IsA(OwnerClass))
	{
		return nullptr;
	}
	
	return StructProp->ContainerPtrToValuePtr<FGameAttributeStat>(Src);
}

float FGameAttribute::GetGameAttributeStatValue(const UCA_GameAttributeSet* Src) const
{
	const FGameAttributeStat* Stat = GetGameAttributeStat(Src);
	return Stat ? Stat->GetCurrentValue() : 0.f;
}

void FGameAttribute::SetGameAttributeStatValue(const float& NewValue, UCA_GameAttributeSet* Dest) const
{
	if (FGameAttributeStat* Stat = GetGameAttributeStat(Dest))
	{
		Stat->SetCurrentValue(NewValue);  
	}
}

void FGameAttribute::SetProperty(FProperty* NewProperty)
{
	check(NewProperty);
	
	Attribute = NewProperty;
	AttributeOwner = NewProperty ? NewProperty->GetOwnerStruct() : nullptr;
	AttributeName = NewProperty ? NewProperty->GetName() : FString();
}
