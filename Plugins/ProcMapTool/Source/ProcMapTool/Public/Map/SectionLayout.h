// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WagonLayout.h"
#include "SectionLayout.generated.h"

USTRUCT(BlueprintType)
struct FSectionLayout
{
	GENERATED_USTRUCT_BODY();

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Map")
	TArray<FWagonLayout> Wagons;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Map")
	TArray<int32> NextSections;
	
	FString ToString() const
	{
		FString Out = "";
		for (auto& Wagon : Wagons)
		{
			Out += Wagon.ToString();
			Out += ", ";
		}
		
		if (!NextSections.IsEmpty())
		{
			Out += TEXT(" -> ");
			for (const int32 Idx : NextSections)
			{
				Out += TEXT("S") + FString::FromInt(Idx) + TEXT(",");
			}
			Out.RemoveFromEnd(TEXT(","));
		}
		
		return Out;
	}
};
