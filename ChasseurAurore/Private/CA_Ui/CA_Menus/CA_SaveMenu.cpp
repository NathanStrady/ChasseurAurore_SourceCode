// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Menus/CA_SaveMenu.h"
#include "CA_Ui/CA_Foundation/CA_SaveButton.h"
#include "CA_Utils/CA_Save/CA_SavingSubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Components/VerticalBox.h"
#include "Kismet/GameplayStatics.h"


void UCA_SaveMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
}

void UCA_SaveMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	Init();
}

UCA_CustomButton* UCA_SaveMenu::GetExitButton()
{
	return ExitButton;
}

void UCA_SaveMenu::Init()
{
	CreateButtons("Save");
	ExitButton->OnClicked().AddUObject(this, &UCommonActivatableWidget::DeactivateWidget);
}

void UCA_SaveMenu::CreateButtons(FString SlotName)
{
	if (!SaveButtonWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("SaveButton is null"));
		return;
	}
	
	SaveBoxContainer->ClearChildren();
	
	for (int i = 0; i < NumberOfSave; i++)
	{
		UCA_SaveButton* SaveButton = CreateWidget<UCA_SaveButton>(this, SaveButtonWidget);
		
		FText SaveButtonText = FText::AsCultureInvariant(SlotName);
		
		SaveButton->SetIndex(i);
		SaveButton->SetName(SlotName);
		SaveButton->OnButtonClick.AddUObject(this, &UCA_SaveMenu::HandleButtonClicked);
		SaveBoxContainer->AddChild(SaveButton);
	}
}

void UCA_SaveMenu::HandleButtonClicked(FString SaveName, int32 Index)
{
	UGameInstance* GI = UGameplayStatics::GetGameInstance(GetWorld());
	UCA_SavingSubsystem* SavingSubsystem = UGameInstance::GetSubsystem<UCA_SavingSubsystem>(GI);
	
	if (!SavingSubsystem)
	{
		UE_LOG(LogTemp, Error, TEXT("SavingSubsystem is null"));
		return;
	}
	
	bool bExists = UGameplayStatics::DoesSaveGameExist(SaveName, Index);
		
	if (bExists)
	{
		SavingSubsystem->LoadMySaveGame(SaveName, true);
	}
	else
	{
		SavingSubsystem->SaveMySaveGame(SaveName, true);
	}
}


