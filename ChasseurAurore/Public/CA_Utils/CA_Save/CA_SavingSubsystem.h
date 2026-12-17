// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "CA_SavingSubsystem.generated.h"

class USaveGame;
class UCA_SaveGame;
/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_SavingSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	protected:
	UPROPERTY()
	TObjectPtr<UCA_SaveGame> CurrentSaveGame;
	
public :
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	
	static UCA_SavingSubsystem* Get(const UObject* WorldContextObject);
	
	void CreateMySaveGame(FString SlotName);
	
	UFUNCTION(BlueprintCallable)
	void LoadMySaveGame(FString SlotName, bool isAsync);
	UFUNCTION(BlueprintCallable)
	void SaveMySaveGame(FString SlotName, bool isAsync);
	
	void OnMySaveGameLoaded(const FString& SlotName, const int32 UserIndex, USaveGame* LoadedMySaveGame);
	void OnMySaveGameSaved(const FString& SlotName, const int32 UserIndex, bool bSuccess);
	
	UFUNCTION(BlueprintCallable, BlueprintPure)
	int32 GetMoneyCount();
	UFUNCTION(BlueprintCallable)
	void SetMoneyCount(int32 NewMoneyCount);
	
};
