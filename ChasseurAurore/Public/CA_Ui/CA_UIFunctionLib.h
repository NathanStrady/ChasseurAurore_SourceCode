// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "Templates/SubclassOf.h"    
#include "CA_UIFunctionLib.generated.h"

struct FGameplayTag;
class UCommonActivatableWidget;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_UIFunctionLib : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "UI", meta = (WorldContext))
	static UCommonActivatableWidget* PushContentToLayer(const UObject* WorldContextObject, FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> Content);
};
