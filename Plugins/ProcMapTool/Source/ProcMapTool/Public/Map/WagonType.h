// Fill out your copyright notice in the Description page of Project Settings.
#pragma once
#include "CoreMinimal.h"

UENUM(BlueprintType, Category = "Map", meta=(ToolTip="Enum class that represents the type of a wagon."))
enum class EWagonType : uint8
{
	None UMETA(DisplayName = "None"),
	Battle UMETA(DisplayName = "Battle"),
	Event UMETA(DisplayName = "Event"),
	Shop UMETA(DisplayName = "Shop"),
};