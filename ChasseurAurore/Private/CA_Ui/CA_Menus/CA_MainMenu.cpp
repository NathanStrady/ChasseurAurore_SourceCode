// Fill out your copyright notice in the Description page of Project Settings.

#include "ChasseurAurore/Public/CA_Ui/CA_Menus/CA_MainMenu.h"
#include "ChasseurAurore/Public/CA_Ui/CA_Foundation/CA_customButton.h"
#include "CommonInputSubsystem.h"
#include "Kismet/GameplayStatics.h"

void UCA_MainMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	NewGameBtn->OnClicked().AddUObject(this, &UCA_MainMenu::OnNewGame);
}

UWidget* UCA_MainMenu::NativeGetDesiredFocusTarget() const
{
	UE_LOG(LogTemp, Warning, TEXT("Get Focus Target"));
	return NewGameBtn;
}

void UCA_MainMenu::OnNewGame()
{
	UGameplayStatics::OpenLevelBySoftObjectPtr(this, NewGameLevel);
}

void UCA_MainMenu::OnInputMethodChanged(ECommonInputType NewInputType)
{
	if (NewInputType == ECommonInputType::Gamepad)
	{
		NewGameBtn->SetFocus();
	}
}

UCA_CustomButton* UCA_MainMenu::GetLoadBtn() const
{
	return LoadBtn;
}

UCA_CustomButton* UCA_MainMenu::GetSettingsBtn() const
{
	return SettingsBtn;
}

UCA_CustomButton* UCA_MainMenu::GetQuitBtn() const
{
	return QuitBtn;
}
