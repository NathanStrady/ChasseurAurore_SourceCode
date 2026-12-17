// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActionWidget.h"
#include "CA_ActionWidget.generated.h"

class UEnhancedInputLocalPlayerSubsystem;
class UInputAction;

/** An Action widget that will get the icon of key that is currently assigned to the common input action on this widget */
UCLASS(BlueprintType, Blueprintable)
class CHASSEURAURORE_API UCA_ActionWidget : public UCommonActionWidget
{
	GENERATED_BODY()
	
public:
	virtual FSlateBrush GetIcon() const override;
	
	UPROPERTY(BlueprintReadOnly, EditAnywhere)
	const TObjectPtr<UInputAction> AssociatedInputAction;
	
private:
	
	UEnhancedInputLocalPlayerSubsystem* GetEnhancedInputLocalPlayer() const;
};
