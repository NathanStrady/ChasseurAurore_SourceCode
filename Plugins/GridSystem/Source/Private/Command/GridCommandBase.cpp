// Fill out your copyright notice in the Description page of Project Settings.


#include "Command/GridCommandBase.h"

bool UGridCommandBase::Execute()
{
	if (bExecuted)
	{
		return false;   
	}
	bExecuted = InternalExecute();
	return bExecuted;
}

bool UGridCommandBase::Undo()
{
	if (!bExecuted || !InternalUndo())
	{
		return false;
	}
	bExecuted = false;
	return true;
}

