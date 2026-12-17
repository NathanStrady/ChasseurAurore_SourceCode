// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_Menus/CA_LoadMenu.h"
#include "CA_Utils/CA_Save/CA_SavingSubsystem.h"
#include "CA_Ui/CA_Foundation/CA_LoadButton.h"
#include "CA_Ui/CA_Foundation/CA_PopupWidget.h"
#include "Components/VerticalBox.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"

void UCA_LoadMenu::HandleButtonClicked(FString LoadName, int32 Index)
{
	UGameInstance* GI = UGameplayStatics::GetGameInstance(GetWorld());
	UCA_SavingSubsystem* SavingSubsystem = UGameInstance::GetSubsystem<UCA_SavingSubsystem>(GI);

	if (!ensure(SavingSubsystem))
	{
		UE_LOG(LogTemp, Error, TEXT("SavingSubsystem is null"));
		return;
	} 
	
	bool bExists = UGameplayStatics::DoesSaveGameExist(LoadName, Index);
	
	if (bExists)
	{
		// TODO: Add a confirmation Popup
		SavingSubsystem->LoadMySaveGame(LoadName, true);
	}
}

void UCA_LoadMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();
}

void UCA_LoadMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	Init();
}

void UCA_LoadMenu::Init()
{
	CreateButtons("Save");
	ExitButton->OnClicked().AddUObject(this, &UCommonActivatableWidget::DeactivateWidget);
}

void UCA_LoadMenu::CreateButtons(const FString& SlotName)
{
	if (!ensure(LoadButtonWidget))
	{
		UE_LOG(LogTemp, Error, TEXT("SaveButton is null"));
		return;
	}
	
	LoadBoxContainer->ClearChildren();
	
	for (int i = 0; i < NumberOfSave; i++)
	{
		UCA_LoadButton* const LoadButton = CreateWidget<UCA_LoadButton>(this, LoadButtonWidget);
		
		const FText LoadButtonText = FText::AsCultureInvariant(SlotName);
		
		LoadButton->SetIndex(i);
		LoadButton->SetName(SlotName);
		LoadButton->OnButtonClick.AddUObject(this, &UCA_LoadMenu::HandleButtonClicked);
		LoadBoxContainer->AddChild(LoadButton);
	}
}
