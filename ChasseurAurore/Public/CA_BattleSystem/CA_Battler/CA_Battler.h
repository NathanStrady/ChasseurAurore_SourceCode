// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattlerDefinition.h"
#include "CA_BattleSystem/CA_Attributes/CA_BaseGameAttributeSet.h"
#include "Components/CA_AbilitySystemComponent.h"
#include "GameFramework/Actor.h"
#include "Grid/Interactable/GridInteractable.h"
#include "CA_Battler.generated.h"

class UUserWidget;
class UActorGridMovementComponent;
class UCA_WorldHealthBar;
class UWidgetComponent;
class UCA_OutlineComponent;
class UBaseAbilitySet;
class UCA_BattlerGridMovementComponent;
class UCA_BattlerDefinition;
class UCA_BaseGameAttributeSet;
class USkeletalMeshComponent;
class UCapsuleComponent;

UCLASS()
class CHASSEURAURORE_API ACA_Battler : public AActor, public IGridInteractable
{
	GENERATED_BODY()

	friend class UCA_BattleManager;
	friend class UCA_Battle;
	friend struct FCA_BattleContext;
	
public:
	// Sets default values for this character's properties
	ACA_Battler();
	
	virtual void OnGridHoverChanged_Implementation(bool bHovered) override;
	virtual void OnGridSelectionChanged_Implementation(bool bSelected) override;
	
	UFUNCTION(BlueprintPure, Category="Battler")
	bool HasBattlerType(const FGameplayTag Type) const { return BattlerType.MatchesTag(Type); }
	
	UFUNCTION(BlueprintPure, Category="Battler")
	FGameplayTag GetBattlerType() const { return BattlerType; }
	
	UFUNCTION(BlueprintPure, Category="Battler")
	const UCA_BattlerDefinition* GetBattlerDefinition() const { return BattlerDefinition; }
	
	UFUNCTION(BlueprintPure, Category="Battler")
	const UCA_OutlineComponent* GetOutlineComponent() const { return Battler_OutlineComponent; }
	
	UFUNCTION(BlueprintPure, Category="Battler")
	UCA_AbilitySystemComponent* GetAbilitySystemComponent() const  { return Battler_AbilitySystemComponent; }
	
	UFUNCTION(BlueprintCallable, Category="Battler|Outline")
	void SetHovered(bool bInHovered);
	
	UFUNCTION(BlueprintCallable)
	void SetFacingRight(bool bRight);

	UFUNCTION(BlueprintCallable, Category="Battler|Outline")
	void SetSelected(bool bInSelected);

	UFUNCTION(BlueprintPure, Category="Battler")
	float GetGroundOffset() const;
	
	UFUNCTION(BlueprintPure, Category="Battler")
	FIntPoint GetIndex() const { return Index; }
	
	UFUNCTION(BlueprintCallable)
	void UpdateHealth();

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetCurrentHP() const { return TestGameAttributeSet->GetHealth(); }
	
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHP() const { return TestGameAttributeSet->GetMaxHealth(); }
	
	UFUNCTION(Blueprintable, Category = "Health")
	float GetHealthPercent() const { return GetCurrentHP()/GetMaxHP(); }
	
	UFUNCTION(BlueprintPure, Category = "TempName")
	FText GetBattlerName() const { return BattlerName; }
	
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Battler | Definition", meta=(ExposeOnSpawn=true))
	TObjectPtr<const UCA_BattlerDefinition> BattlerDefinition;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Components")
	TObjectPtr<UCapsuleComponent> Battler_CapsuleComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Components",
		meta=(EditCondition="BattlerDefinition == nullptr"))
	TObjectPtr<UStaticMeshComponent> Battler_SkeletalMeshComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Components")
	TObjectPtr<UCA_AbilitySystemComponent> Battler_AbilitySystemComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Components")
	TObjectPtr<UActorGridMovementComponent> Battler_ActorGridMovementComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Components")
	TObjectPtr<UCA_OutlineComponent> Battler_OutlineComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Components")
	TObjectPtr<UWidgetComponent> Battler_HealthBarWidgetComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battler | Abilities")
	TObjectPtr<UBaseAbilitySet> Battler_AbilitySet;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Battler | Type", meta=(EditCondition="BattlerDefinition == nullptr"))
	FGameplayTag BattlerType;
	
	UPROPERTY(Transient, VisibleAnywhere, Category="Battler | Index On Grid")
	FIntPoint Index = FIntPoint(INDEX_NONE, INDEX_NONE);
	
	UPROPERTY(EditDefaultsOnly, Category="Battler | Name")
	FText BattlerName; 
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Battler | Attribute")
	TObjectPtr<UCA_BaseGameAttributeSet> TestGameAttributeSet;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadWrite, Category="Battler | WidgetClass")
	TSubclassOf<UUserWidget> Battler_WorldHealthBar;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnCurrentHPUpdated, float, NewHPUpdate);
	UPROPERTY(VisibleAnywhere, Transient, BlueprintReadOnly)
	FOnCurrentHPUpdated OnCurrentHPUpdated;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnMaxHPUpdated, float, NewMaxHPUpdate);
	UPROPERTY(VisibleAnywhere, Transient, BlueprintReadOnly)
	FOnMaxHPUpdated OnMaxHPUpdated;
	
	virtual void BeginPlay() override;
public:
	UFUNCTION()
	FOnCurrentHPUpdated& GetCurrentHPUpdated() { return OnCurrentHPUpdated; }
	
	UFUNCTION()
	FOnMaxHPUpdated& GetMaxHPUpdated() { return OnMaxHPUpdated; }
	
	// TODO : Delete later
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battler | Values")
	float Health = 0;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battler | Values")
	float MaxHealth = 0;
	
private:
	FRotator FixedRotation = FRotator::ZeroRotator;
};
