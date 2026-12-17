// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_Ui/CA_Foundation//CA_CustomButton.h"
#include "CA_MainMenu.generated.h"

class UCA_CustomButton;


UCLASS()
class CHASSEURAURORE_API UCA_MainMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
	protected:
	
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* NewGameBtn;
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* LoadBtn;
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* SettingsBtn;
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* QuitBtn;
	
	UPROPERTY(EditAnywhere, Category = "Main Menu")
	TSoftObjectPtr<UWorld> NewGameLevel;
	
	virtual void NativeOnInitialized() override;
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	
	virtual void OnNewGame();

	virtual void OnInputMethodChanged(ECommonInputType NewInputType);
	
public:
	
	virtual UCA_CustomButton* GetLoadBtn() const;
	virtual UCA_CustomButton* GetSettingsBtn() const;
	virtual UCA_CustomButton* GetQuitBtn() const;
};
