// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HUDGameplay.generated.h"

class UCA_BattlerSelectionComponent;
class UCommonActivatableWidget;
class UCA_TrainVM;
class UCA_Battle;
class UCA_BattleManager;
class UCA_SkillBarViewModel;
class ACA_Battler;
class UCA_HUDWidget;
class UCA_UnitVM;

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API AHUDGameplay : public AHUD
{
	GENERATED_BODY()
	
public:
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HUDGameplay")
	TSubclassOf<UCommonActivatableWidget> CommonHUDWidgetClass;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category = "HUDGameplay")
	TObjectPtr<ACA_Battler> CurrentBattler;
	
	UFUNCTION(Blueprintable)
	void OnHealthUpdated(float CurrentHealth);
	
	UFUNCTION(Blueprintable)
	void OnMaxHealthUpdated(float MaxHealth);
	
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void SetBattlerDefinition(ACA_Battler* Battler) const;

protected:
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUDGameplay")
	TObjectPtr<UCA_UnitVM> UnitViewModel;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUDGameplay")
	TObjectPtr<UCA_SkillBarViewModel> SkillBarVM;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUDGameplay")
	TObjectPtr<UCA_TrainVM> TrainVM;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	TObjectPtr<UCommonActivatableWidget> HUDWidget;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "HUD")
	UCA_HUDWidget* WidgetHUD;
	
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintCallable, Category = "HUD")
	void AddAllEvent(ACA_Battler* Battler) const;
	
	void RemoveAllEvent(ACA_Battler* Battler) const;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	UFUNCTION()
	void OnChosenBattlerChanged(ACA_Battler* OldBattler, ACA_Battler* NewBattler);
	
	TWeakObjectPtr<UCA_BattlerSelectionComponent> SelectionComponent;
	TWeakObjectPtr<UCA_BattleManager> BattleManager;
	TWeakObjectPtr<UCA_Battle> TrainBattle;
	FDelegateHandle ContchouctorCreatedHandle;
};
