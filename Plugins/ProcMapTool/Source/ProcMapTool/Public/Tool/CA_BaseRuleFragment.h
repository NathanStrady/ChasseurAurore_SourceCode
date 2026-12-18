// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BaseRuleFragment.generated.h"


UCLASS(MinimalAPI, DefaultToInstanced, EditInlineNew, Abstract)
class UCA_BaseRuleFragment : public UObject
{
	GENERATED_BODY()

public:
	UCA_BaseRuleFragment(const FObjectInitializer& ObjectInitializer = FObjectInitializer());
	
protected:
	void Execute();
	
};

