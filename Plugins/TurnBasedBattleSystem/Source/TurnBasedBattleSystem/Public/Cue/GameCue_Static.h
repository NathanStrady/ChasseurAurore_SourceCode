// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "UObject/Object.h"
#include "Cue/GameCue_Types.h"
#include "GameCue_Static.generated.h"

UCLASS(Blueprintable)
class TURNBASEDBATTLESYSTEM_API UGameCue_Static : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly, Category="GameCue")
	FGameplayTag GameCueTag;
	
	virtual void HandleGameCue(AActor* Target, const EGameCueEvent EventType, const FGameCueParams& Params);
	
	UWorld* GetWorld() const override;

	
	UFUNCTION(BlueprintImplementableEvent, Category="GameCue", DisplayName = "HandleGameCue", meta=(ScriptName = "HandleGameCue", ForceAsFunction))
	void BP_HandleGameCue(AActor* Target, EGameCueEvent EventType, const FGameCueParams& Params);
	
	UFUNCTION(BlueprintNativeEvent, Category="GameCue")
	bool OnExecute(AActor* Target, const FGameCueParams& Params);
	
	UFUNCTION(BlueprintNativeEvent, Category="GameCue")
	bool OnActive(AActor* Target, const FGameCueParams& Params);
	
	UFUNCTION(BlueprintNativeEvent, Category="GameCue")
	bool WhileActive(AActor* Target, const FGameCueParams& Params);
	
	UFUNCTION(BlueprintNativeEvent, Category="GameCue")
	bool OnRemove(AActor* Target, const FGameCueParams& Params);
	
	

	
};
