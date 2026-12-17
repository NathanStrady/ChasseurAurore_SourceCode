// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "MVVMViewModelBase.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "Styling/SlateBrush.h"
#include "CA_UnitVM.generated.h"

/**
 * Info of the unit : name, portrait, HP, abilities, status effects
 */

class UCA_BattlerDefinition;
class UTexture2D;

UCLASS()
class CHASSEURAURORE_API UCA_UnitVM : public UMVVMViewModelBase
{
	GENERATED_BODY()
	
public:
	void SetID(int32 NewID);
	void SetBattlerName(const FText& NewBattlerName);
	void SetCurrentHP(float NewCurrentHP);
	void SetMaxHP(float NewMaxHP);
	void SetPortrait(const FSlateBrush& NewPortrait);
	void SetBattlerDefinition(const UCA_BattlerDefinition* NewBattlerDefinition);
	
	void SetBattlerTempName(const ACA_Battler* Battler);
	
	UFUNCTION(BlueprintPure, FieldNotify)
	int32 GetID() const { return ID; }
	UFUNCTION(BlueprintPure, FieldNotify)
	FText GetBattlerName() const { return BattlerName; }
	UFUNCTION(BlueprintPure, FieldNotify)
	FSlateBrush GetPortrait() const { return Portrait; }
	UFUNCTION(BlueprintPure, FieldNotify)
	float GetCurrentHP() const { return CurrentHP; }
	UFUNCTION(BlueprintPure, FieldNotify)
	float GetMaxHP() const { return MaxHP; }
	UFUNCTION(BlueprintPure, FieldNotify)
	const UCA_BattlerDefinition* GetBattlerDefinition() const { return BattlerDefinition; }
	UFUNCTION(BlueprintPure, FieldNotify)
	float GetHealthPercent() const;
	UFUNCTION(BlueprintPure, FieldNotify)
	FText GetHealthText() const;
	
protected:
	
	UPROPERTY(BlueprintReadOnly, Setter, Getter, FieldNotify, Category = "UnitInfo")
	int32 ID = 0;
	UPROPERTY(BlueprintReadOnly, Setter, Getter, FieldNotify, Category = "UnitInfo")
	FText BattlerName = FText::GetEmpty();
	UPROPERTY(BlueprintReadOnly, Setter, Getter, FieldNotify, Category = "UnitInfo")
	FSlateBrush Portrait;
	
	UPROPERTY(BlueprintReadOnly, Setter, Getter, FieldNotify, Category = "UnitInfo")
	float CurrentHP = 0.f;
	UPROPERTY(BlueprintReadOnly, Setter, Getter, FieldNotify, Category = "UnitInfo")
	float MaxHP = 0.f;
	
	UPROPERTY(BlueprintReadOnly, Setter, Getter, FieldNotify, Category = "UnitInfo")
	const UCA_BattlerDefinition* BattlerDefinition = nullptr;
};
