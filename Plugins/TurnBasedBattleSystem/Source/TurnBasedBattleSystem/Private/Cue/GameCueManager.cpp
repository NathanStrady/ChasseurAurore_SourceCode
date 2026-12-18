// Fill out your copyright notice in the Description page of Project Settings.


#include "Cue/GameCueManager.h"
#include "Cue/GameCueSettings.h"
#include "Cue/GameCue_Static.h"
#include "Engine/World.h"

TWeakObjectPtr<UWorld> UGameCueManager::CachedWorld = nullptr;

void UGameCueManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	const UGameCueSettings* Settings = GetDefault<UGameCueSettings>();
	for (const auto& CueSoftClass : Settings->Cues)
	{
		if (UClass* Class = CueSoftClass.LoadSynchronous())
		{
			UGameCue_Static* const Cue = Class->GetDefaultObject<UGameCue_Static>();
			if (!Cue)
			{
				continue;
			}
			
			if (Cue->GameCueTag.IsValid())
				CueMap.Add(Cue->GameCueTag, Cue);
		}
	}
}

void UGameCueManager::Deinitialize()
{
	if (CachedWorld == GetWorld())
	{
		CachedWorld = nullptr;
	}
	CueMap.Empty();
	Super::Deinitialize();
}

void UGameCueManager::HandleCue(FGameplayTag Tag, AActor* Target, EGameCueEvent EventType, const FGameCueParams& Params)
{
	CachedWorld = GetWorld();
	for (FGameplayTag T = Tag; T.IsValid(); T = T.RequestDirectParent())
	{
		if (const TObjectPtr<UGameCue_Static>* Found = CueMap.Find(T))
		{
			(*Found)->HandleGameCue(Target, EventType, Params);
			return;
		}
	}
}
