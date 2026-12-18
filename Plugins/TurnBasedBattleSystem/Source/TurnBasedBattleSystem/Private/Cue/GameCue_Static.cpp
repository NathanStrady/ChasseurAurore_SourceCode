// Fill out your copyright notice in the Description page of Project Settings.


#include "Cue/GameCue_Static.h"

#include "Cue/GameCueManager.h"
#include "Cue/GameCue_Types.h"


bool UGameCue_Static::OnExecute_Implementation(AActor* Target, const FGameCueParams& Params)
{
	return false;
}

bool UGameCue_Static::OnActive_Implementation(AActor* Target, const FGameCueParams& Params)
{
	return false;
}

bool UGameCue_Static::WhileActive_Implementation(AActor* Target, const FGameCueParams& Params)
{
	return false;
}

bool UGameCue_Static::OnRemove_Implementation(AActor* Target, const FGameCueParams& Params)
{
	return false;
}

void UGameCue_Static::HandleGameCue(AActor* Target, const EGameCueEvent EventType, const FGameCueParams& Params)
{
	if (IsValid(Target))
	{
		BP_HandleGameCue(Target, EventType, Params);
		
		switch (EventType)
		{
			case EGameCueEvent::OnActive:
				OnActive(Target, Params);
				break;
				
			case EGameCueEvent::WhileActive:
				WhileActive(Target, Params);
				break;
				
			case EGameCueEvent::Executed:
				OnExecute(Target, Params);
				break;
				
			case EGameCueEvent::Removed:
				OnRemove(Target, Params);
				break;
				
			default: 
				ensureMsgf(false, TEXT("%s::HandleGameCue(): Invalid Event Type."), *GetNameSafe(this));
				break;
		}
	}
}

UWorld* UGameCue_Static::GetWorld() const
{
	return UGameCueManager::GetCachedWorldForGameCues();
}
