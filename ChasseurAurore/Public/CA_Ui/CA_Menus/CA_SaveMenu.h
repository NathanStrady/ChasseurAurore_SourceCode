// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_SaveMenu.generated.h"

class UCA_SaveButton;
class UCA_CustomButton;
class UVerticalBox;
class UCommonHierarchicalScrollBox;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_SaveMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* ExitButton;
	
	// Functions
	void HandleButtonClicked(FString SaveName, int32 Index);
	
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI Variables")
	TSubclassOf<UCA_SaveButton> SaveButtonWidget;
	
	UPROPERTY(meta = (BindWidget))
	UVerticalBox* SaveBoxContainer;
	
public:
	
	// Variable
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI Variables")
	int32 NumberOfSave;
	
	UFUNCTION()
	UCA_CustomButton* GetExitButton();
	
	UFUNCTION(BlueprintCallable, Category = "UI Variables")
	void Init();
	
	UFUNCTION(BlueprintCallable, Category = "UI Variables")
	void CreateButtons(FString SlotName);
};
