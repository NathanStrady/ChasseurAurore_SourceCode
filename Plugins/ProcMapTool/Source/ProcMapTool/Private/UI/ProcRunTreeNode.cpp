// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ProcRunTreeNode.h"

bool SProcRunTreeNode::GetCircleCenterAbsolute(FVector2D& OutCenter) const
{
	if (!CircleBox.IsValid())
	{
		return false;
	}

	const FGeometry& Geo = CircleBox->GetPaintSpaceGeometry();
	if (Geo.GetLocalSize().IsNearlyZero())
	{
		return false;
	}

	OutCenter = FVector2D(Geo.GetAbsolutePosition() + Geo.GetAbsoluteSize() * 0.5f);
	return true;
}
