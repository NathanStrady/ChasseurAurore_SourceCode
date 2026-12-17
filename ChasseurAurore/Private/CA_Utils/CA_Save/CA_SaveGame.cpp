// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Utils/CA_Save/CA_SaveGame.h"


void UCA_SaveGame::Initialize(FString InSlotName)
{
	SlotName = InSlotName;
}

FString UCA_SaveGame::GetSlotName()
{
	return SlotName;
}
