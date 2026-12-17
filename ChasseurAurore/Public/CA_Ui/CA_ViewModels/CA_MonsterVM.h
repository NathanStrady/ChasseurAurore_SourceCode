// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "CA_MonsterVM.generated.h"

/**
 * 
 */
UCLASS(BlueprintType)
class CHASSEURAURORE_API UCA_MonsterVM : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	void SetTurnBeforeAction(int32 NewValue);
	int32 GetTurnBeforeAction() const { return TurnBeforeAction; };
	
	/** Derived text, bind your CommonTextBlock to this in the View Bindings panel */
	UFUNCTION(BlueprintPure, FieldNotify)
	FText GetCountdownText() const;
	
private:
	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess = "true"))
	int32 TurnBeforeAction = 0;
};
