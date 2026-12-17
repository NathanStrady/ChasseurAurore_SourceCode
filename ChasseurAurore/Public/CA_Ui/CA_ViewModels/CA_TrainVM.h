// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "CA_TrainVM.generated.h"

class UCA_BattlePhase_Contchouctor;
class UCA_BattleManager;
class UCA_Battle;
/**
 * 
 */
UCLASS(BlueprintType)
class CHASSEURAURORE_API UCA_TrainVM : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	void BindToBattleManager(UCA_BattleManager* InBattleManager);
	void Unbind();

	void SetCyclesBeforePush(int32 NewValue);
	int32 GetCyclesBeforePush() const { return CyclesBeforePush; }

	void SetPushDirection(const FIntPoint& NewValue);
	FIntPoint GetPushDirection() const { return PushDirection; }

	void SetIsActive(bool bNewValue);
	bool GetIsActive() const { return bIsActive; }

	/** Bind your CommonTextBlock to this. Empty when the train is inactive. */
	UFUNCTION(BlueprintPure, FieldNotify)
	FText GetCountdownText() const;

	/** True on the last cycle before the push: drive a red color / pulse animation with it. */
	UFUNCTION(BlueprintPure, FieldNotify)
	bool IsPushImminent() const { return bIsActive && CyclesBeforePush == 1; }

private:
	UFUNCTION(Blueprintable)
	void HandleNextPushScheduled(const FIntPoint& Direction, int32 RoundsRemaining);

	UFUNCTION()
	void HandleBattleDestroyed(UCA_Battle* Battle);

	void RefreshFromContchouctor(const UCA_BattlePhase_Contchouctor* Contchouctor);
	
	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess = "true"))
	int32 CyclesBeforePush = 0;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter, Getter, meta = (AllowPrivateAccess = "true"))
	FIntPoint PushDirection = FIntPoint::ZeroValue;

	UPROPERTY(BlueprintReadOnly, FieldNotify, Setter = "SetIsActive", Getter = "GetIsActive", meta = (AllowPrivateAccess = "true"))
	bool bIsActive = false;

	TWeakObjectPtr<UCA_BattleManager> BattleManager;
};
