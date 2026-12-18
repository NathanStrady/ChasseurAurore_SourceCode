// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameCue_Types.h"
#include "GameplayTagContainer.h"
#include "Subsystems/WorldSubsystem.h"
#include "GameCueManager.generated.h"

class UGameCue_Static;
struct FGameplayTag;

UCLASS()
class TURNBASEDBATTLESYSTEM_API UGameCueManager : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable)
	void ExecuteCue(FGameplayTag Tag, AActor* Target, const FGameCueParams& Params)
	{
		HandleCue(Tag, Target, EGameCueEvent::Executed, Params);
	}

	void HandleCue(FGameplayTag Tag, AActor* Target, EGameCueEvent EventType, const FGameCueParams& Params);
	
	static UWorld* GetCachedWorldForGameCues() { return CachedWorld.Get(); }
	
private:
	UPROPERTY()
	TMap<FGameplayTag, TObjectPtr<UGameCue_Static>> CueMap;
		
	static TWeakObjectPtr<UWorld> CachedWorld;	
};
