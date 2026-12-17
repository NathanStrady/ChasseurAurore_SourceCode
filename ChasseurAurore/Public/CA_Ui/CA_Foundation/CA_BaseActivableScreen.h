// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_BaseActivableScreen.generated.h"

struct FUIInputConfig;

UENUM(BlueprintType)
enum class ECAWidgetInputMode : uint8
{
	Default,
	GameAndMenu,
	Game,
	Menu
};

/**
 * 
 */

UCLASS(Abstract, Blueprintable)
class CHASSEURAURORE_API UCA_BaseActivableScreen : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	UCA_BaseActivableScreen(const FObjectInitializer& ObjectInitializer);
	
public:
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	
#if WITH_EDITOR
	virtual void ValidateCompiledWidgetTree(const UWidgetTree& BlueprintWidgetTree, class IWidgetCompilerLog& CompileLog) const override;
#endif
	
protected:
	/** The desired input mode to use while this UI is activated, for example do you want key presses to still reach the game/player controller ? */
	UPROPERTY(EditDefaultsOnly, Category = Input)
	ECAWidgetInputMode InputConfig = ECAWidgetInputMode::Default;
	
	/** 
	 * The viewport captures the mouse and keeps it captured. 
	 * Typical for FPS-style camera control.    
	 */
	UPROPERTY(EditDefaultsOnly, Category = Input)
	EMouseCaptureMode GameMouseCaptureMode = EMouseCaptureMode::CapturePermanently_IncludingInitialMouseDown;
};
 