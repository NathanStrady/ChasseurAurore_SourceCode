// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "WagonType.h"
#include "WagonLayout.generated.h"

USTRUCT(BlueprintType)
struct FWagonLayout
{
	GENERATED_USTRUCT_BODY();

public:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	EWagonType WagonType;

	FString ToString() const
	{
		FString Out = "";
		switch (WagonType)
		{
			case EWagonType::Battle:
				Out += "B";
				break;
			
			case EWagonType::Shop:
				Out += "S";
				break;
			
			case EWagonType::Event:
				Out += "E";
				break;
			
			case EWagonType::None:
				Out += "N";
				break;
			
			default:
				ensureMsgf(false, TEXT("FWagonLayout::ToString() : Unhandled Wagon Type, '?' Is being printed as default value."));
				Out += "?";
				break;
				
		}
		return Out;
	}
};
