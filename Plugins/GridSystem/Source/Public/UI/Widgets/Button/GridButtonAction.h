// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "Components/Image.h"
#include "GridButtonAction.generated.h"

class UGridActionBase;
class UGridInteractionComponent;
class UCommonTextBlock;

UCLASS()
class GRIDSYSTEM_API UGridButtonAction : public UCommonButtonBase
{
	GENERATED_BODY()
	
	UGridButtonAction(const FObjectInitializer& ObjectInitializer);
	
public:
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;
	
	/** Enables or disables the button. When disabled, the reason replaces the tooltip and a selected action is released. */
	UFUNCTION(BlueprintCallable, Category="Grid | Action")
	void SetActionEnabled(bool bEnabled, const FText& DisabledReason = FText::GetEmpty());

	/** Updates the secondary text at runtime (cost, hotkey...). */
	UFUNCTION(BlueprintCallable, Category="Grid | Action")
	void SetSecondaryText(const FText& NewText);
	
protected:
	virtual void NativePreConstruct() override;
	virtual void NativeOnSelected(bool bBroadcast) override;
	virtual void NativeOnDeselected(bool bBroadcast) override;
	
	UFUNCTION(BlueprintPure, Category="Grid | Action")
	bool IsMyActionSelected() const;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Text", DisplayName="Action Text")
	FText GridButtonAction_ActionText;
	
	UPROPERTY(BlueprintReadOnly, meta=(BindWidget))
	TObjectPtr<UCommonTextBlock> GridButtonAction_TextBlock;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Text", meta=(DisplayName="Secondary Text"))
	FText GridButtonAction_SecondaryText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Text", meta=(DisplayName="Tooltip"))
	FText GridButtonAction_TooltipText;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Configuration | Icon", meta=(DisplayName="Icon"))
	FSlateBrush GridButtonAction_Icon;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> GridButtonAction_SecondaryTextBlock;

	UPROPERTY(BlueprintReadOnly, meta=(BindWidgetOptional))
	TObjectPtr<UImage> GridButtonAction_IconImage;
	
	/** Action selected when this button is clicked. */
	UPROPERTY(EditAnywhere, Instanced, BlueprintReadOnly, DisplayName="Action")
	TObjectPtr<UGridActionBase> GridButtonAction_Action;

	UPROPERTY(Transient, BlueprintReadOnly)
	TObjectPtr<UGridInteractionComponent> InteractionComponent;
	
private:
	UFUNCTION()
	void InternalOnSelectedActionChanged(const UGridActionBase* Action);
};
