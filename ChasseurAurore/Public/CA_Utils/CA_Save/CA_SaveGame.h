// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "CA_SaveGame.generated.h"

UCLASS()
class CHASSEURAURORE_API UCA_SaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	// We are using TArray<uint8>, a byte array. That just how the serializer works.
	
	UPROPERTY(VisibleAnywhere, Category = Basic)
	FString SlotName;
	
	UPROPERTY()
	int32 Money;
	
	public:
	void Initialize(FString InSlotName);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	FString GetSlotName();
};
