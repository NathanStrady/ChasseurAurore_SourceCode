// Fill out your copyright notice in the Description page of Project Settings.


#include "ChasseurAurore/Public/CA_Utils/CA_Save/CA_SavingSubsystem.h"
#include "CA_Utils/CA_Save/CA_SaveGame.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Serialization/MemoryWriter.h"
#include "Serialization/MemoryReader.h"
#include "Kismet/GameplayStatics.h"


void UCA_SavingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	//LoadMySaveGame(CurrentSaveGame->SlotName,false);
}

void UCA_SavingSubsystem::CreateMySaveGame(FString SlotName)
{
	CurrentSaveGame = Cast<UCA_SaveGame>(UGameplayStatics::CreateSaveGameObject(UCA_SaveGame::StaticClass()));
	if (!CurrentSaveGame)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to create Save"));
		return;
	}
	
	// Set default save values from other sources
	CurrentSaveGame->Money = 0;
	CurrentSaveGame->SlotName = SlotName;
	
	SaveMySaveGame(CurrentSaveGame->SlotName, false);
}

void UCA_SavingSubsystem::LoadMySaveGame(FString SlotName, bool isAsync)
{
	UE_LOG(LogTemp, Log, TEXT("Loading %s %d."), *SlotName, isAsync);
	if (isAsync)
	{
		FAsyncLoadGameFromSlotDelegate LoadedDelegate;
		LoadedDelegate.BindUObject(this, &UCA_SavingSubsystem::OnMySaveGameLoaded);
		UGameplayStatics::AsyncLoadGameFromSlot(SlotName, 0, LoadedDelegate);
	}
	else
	{
		CurrentSaveGame = Cast<UCA_SaveGame>(UGameplayStatics::LoadGameFromSlot(SlotName, 0));
		if (!CurrentSaveGame)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to load %s. Creating..."), *SlotName);
			CreateMySaveGame(SlotName);
		}
		
		// Get Save values that are owned by other classes
	}
}

void UCA_SavingSubsystem::SaveMySaveGame(FString SlotName, bool isAsync)
{
	if (!CurrentSaveGame)
	{
		UE_LOG(LogTemp, Error, TEXT("No SaveGame to Save!"));
		return;
	}
	
	// Set SaveGame values that are owned by other classes
	
	UE_LOG(LogTemp, Log, TEXT("Save %s %d."), *SlotName, isAsync);
	if (isAsync)
	{
		FAsyncSaveGameToSlotDelegate SavedDelegate;
		SavedDelegate.BindUObject(this, &UCA_SavingSubsystem::OnMySaveGameSaved);
		UGameplayStatics::AsyncSaveGameToSlot(CurrentSaveGame, SlotName, 0, SavedDelegate);
	}
	else
	{
		bool IsSuccess = UGameplayStatics::SaveGameToSlot(CurrentSaveGame, SlotName, 0);
		if (!IsSuccess)
		{
			UE_LOG(LogTemp, Error, TEXT("Failed to save %s."), *SlotName);
		}
	}
}

void UCA_SavingSubsystem::OnMySaveGameLoaded(const FString& SlotName, const int32 UserIndex,USaveGame* LoadedMySaveGame)
{
	CurrentSaveGame = Cast<UCA_SaveGame>(LoadedMySaveGame);
	if (!CurrentSaveGame)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to Async Load SaveGame %s"), *SlotName);
		CreateMySaveGame(SlotName);
	}
	
	// Get SaveGame values that are owned by other classes
}

void UCA_SavingSubsystem::OnMySaveGameSaved(const FString& SlotName, const int32 UserIndex, bool bSuccess)
{
	if (!bSuccess)
	{
		UE_LOG(LogTemp, Error, TEXT("Failed to Async Save SaveGame %s."), *SlotName);
		return;
	}
	
	// Some notification
}

int32 UCA_SavingSubsystem::GetMoneyCount()
{
	if (!CurrentSaveGame)
	{
		UE_LOG(LogTemp, Error, TEXT("No SaveGame to Load!"));
		return -1;
	}
	
	return CurrentSaveGame->Money;
}

void UCA_SavingSubsystem::SetMoneyCount(int32 NewMoneyCount)
{
	if (!CurrentSaveGame)
	{
		UE_LOG(LogTemp, Error, TEXT("No SaveGame to Load!"));
		return;
	}
	
	CurrentSaveGame->Money = NewMoneyCount;
}
