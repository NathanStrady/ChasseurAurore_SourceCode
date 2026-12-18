// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "FloorLayout.h"
#include "MapLayout.generated.h"

// TODO : Optimize a little bit and add the second part of the generation
USTRUCT(BlueprintType)
struct FMapLayout
{
	GENERATED_USTRUCT_BODY();

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Map")
	TArray<FFloorLayout> Floors;
	
	FString ToString() const
	{
		FString Out;
		for (const FFloorLayout& Floor : Floors)
		{
			Out += Floor.ToString() + TEXT("\n");
		}
		return Out;
	}
};
