// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_LoadMenu.generated.h"

class UCA_PopupWidget;
class UCA_LoadButton;
class UCA_CustomButton;
class UVerticalBox;
class UCommonHierarchicalScrollBox;

/**
 * 
 */

UCLASS()
class CHASSEURAURORE_API UCA_LoadMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
private:
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* ExitButton;
	
	// Functions
	void HandleButtonClicked(FString SaveName, int32 Index);
	
	virtual void NativeOnInitialized() override;
	virtual void NativeConstruct() override;
	
protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI Variables")
	TSubclassOf<UCA_LoadButton> LoadButtonWidget = nullptr;
	
	UPROPERTY(EditAnywhere, Category = "Container")
	TSubclassOf<UCA_PopupWidget> PopupMenuClass = nullptr;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UVerticalBox> LoadBoxContainer = nullptr;
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI Variables")
	int32 NumberOfSave;
	
	UFUNCTION(BlueprintPure, Category = "UI Variables")
	UCA_CustomButton* GetExitButton() { return ExitButton; }
	
	UFUNCTION(BlueprintCallable, Category = "UI Variables")
	void Init();
	
	UFUNCTION(BlueprintCallable, Category = "UI Variables")
	void CreateButtons(const FString& SlotName);
};
