// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Styling/SlateBrush.h"
#include "CA_TrainMovementUI.generated.h"

class UImage;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_TrainMovementUI : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	
	UFUNCTION(BlueprintCallable, Category = "TrainMovementUI")
	void ChangeDirectionImage(FIntPoint Direction);

protected:
	
	UPROPERTY(EditDefaultsOnly, Category = "TrainMovementUI")
	FSlateBrush TrainImage;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UImage> PushDirectionImage;
	
	UPROPERTY(EditDefaultsOnly, Category = "TrainMovementUI")
	TMap<FIntPoint, FSlateBrush> PushDirectionImages;
	
};
