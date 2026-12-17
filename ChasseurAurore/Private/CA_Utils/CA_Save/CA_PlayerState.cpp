// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Utils/CA_Save/CA_PlayerState.h"

void ACA_PlayerState::SetMoney(const int NewMoney)
{
	Money = NewMoney;
}

void ACA_PlayerState::ConsumeSparks(const int32 AmountToConsume)
{
	AddSparks(-AmountToConsume);
}

void ACA_PlayerState::SetSparks(const int32 NewSparks)
{
	Sparks = FMath::Clamp(NewSparks, 0, MaxSparks);
	OnSparksChanged.Broadcast(Sparks, MaxSparks);
}

void ACA_PlayerState::AddSparks(const int32 NewSparks)
{
	SetSparks(Sparks + NewSparks);
}
