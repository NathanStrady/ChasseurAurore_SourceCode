// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "CA_PlayerState.generated.h"

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API ACA_PlayerState : public APlayerState
{
	GENERATED_BODY()
	
public :
	
	UFUNCTION(Category = PlayerState, BlueprintCallable, BlueprintPure)
	int32 GetMoney() const { return Money; };
	
	UFUNCTION(Category = PlayerState, BlueprintCallable)
	void SetMoney(const int NewMoney);
	
	UFUNCTION(Category = PlayerState, BlueprintPure)
	int32 GetSparks() const { return Sparks; }
	
	UFUNCTION(Category = PlayerState, BlueprintCallable)
	void SetSparks(const int32 NewSparks);
	
	UFUNCTION(Category = PlayerState, BlueprintCallable)
	void AddSparks(const int32 NewSparks);
	
	void ConsumeSparks(const int32 AmountToConsume);

	UFUNCTION(Category = PlayerState, BlueprintPure)
	int32 GetMaxSparks() const { return MaxSparks; }
	
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSparksChanged, int32 /*Current*/, int32 /*Max*/);
	FOnSparksChanged OnSparksChanged;
protected:
	
	// Clément LI : Temporary, may change location later.
	UPROPERTY(EditAnywhere, Category = "Resources")
	int32 Sparks;
	
	UPROPERTY(EditAnywhere, Category = "Resources")
	int32 MaxSparks;
	
	UPROPERTY(SaveGame, Category = PlayerState, EditAnywhere)
	int32 Money;
};
