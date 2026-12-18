// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "SectionLayout.h"
#include "FloorLayout.generated.h"

USTRUCT(BlueprintType)
struct FFloorLayout
{
	GENERATED_USTRUCT_BODY();
	
	FFloorLayout()
	{
		FloorNumber = 0;
	}
	
	FFloorLayout(const int32 InFloorNumber, const int32 InNumberOfSectionsPerFloor)
	{
		FloorNumber = InFloorNumber;
	}
	
public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Map")
	TArray<FSectionLayout> Sections;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Map")
	int32 FloorNumber;
	
	FString ToString() const
	{
		FString Out = "";
		for (auto& Section : Sections)
		{
			Out += "[";
			Out += Section.ToString();
			Out += "] ";
		}
		return Out;
	}
};
