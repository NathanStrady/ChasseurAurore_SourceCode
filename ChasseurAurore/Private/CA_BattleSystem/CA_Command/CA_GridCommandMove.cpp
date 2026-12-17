// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Command/CA_GridCommandMove.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"

void UCA_GridCommandMove::SetPath(const TArray<FIntPoint>& InPath)
{
	From = Battler->GetIndex();
	To = InPath.Last();
	Path = InPath;
}

bool UCA_GridCommandMove::InternalExecute()
{
	return true;
}

bool UCA_GridCommandMove::InternalUndo()
{
	TArray<FIntPoint> ReversePath = Path;
	Algo::Reverse(ReversePath);
	return true;
}