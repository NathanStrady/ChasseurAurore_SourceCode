// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Styling/SlateTypes.h" 
#include "Styling/CoreStyle.h"
#include "CommonTextBlock.h"
#include "SpinBoxBaseStyle.generated.h"

class UCommonTextStyle;

/** Style of a USpinBox_Base. Create a Blueprint child and edit its defaults. */
UCLASS(Abstract, Blueprintable, ClassGroup = "UI", meta = (DisplayName = "SpinBox Style"))
class GRIDSYSTEM_API USpinBoxBaseStyle : public UObject
{
	GENERATED_BODY()

public:
	USpinBoxBaseStyle();

	/** Look of the spin box itself (backgrounds, arrows, text color, padding). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Style")
	FSpinBoxStyle SpinBoxStyle = FCoreStyle::Get().GetWidgetStyle<FSpinBoxStyle>("SpinBox");

	/** Text style of the label (global name). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Style")
	TSubclassOf<UCommonTextStyle> TextStyle;
};
