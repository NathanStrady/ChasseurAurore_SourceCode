// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "Engine/DataTable.h"
#include "Styling/SlateBrush.h"
#include "CA_BattlerDefinition.generated.h"


class UAnimInstance;
class USkeletalMesh;
class UTexture2D;


USTRUCT(BlueprintType)
struct FBattlerStatDefinition : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Stat", meta=(ClampMin="0.0"))
	float MaxHP = 100.f;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Stat", meta=(ClampMin="0.0"))
	int32 MaxMovementPoint = 2;
};

UCLASS()
class CHASSEURAURORE_API UCA_BattlerDefinition : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Battler | Type", meta=(Categories="Battler.Type"))
	FGameplayTag BattlerType;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Battler | UI")
	FText BattlerName;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Battler | UI", meta=(MultiLine=true))
	FText BattlerDescription;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Battler | UI")
	FSlateBrush BattlerPortrait;

	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Battler | UI")
	TObjectPtr<UTexture2D> BattlerTurnOrderIcon;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Battler | World Representation")
	TObjectPtr<USkeletalMesh> BattlerMesh;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly, Category="Battler | World Representation")
	TSubclassOf<UAnimInstance> BattlerAnimationInstanceClass;
	
	UPROPERTY(BlueprintReadOnly, EditDefaultsOnly, Category="Battler | Stats",
	meta=(RowType="/Script/ChasseurAurore.BattlerStatDefinition"))
	FDataTableRowHandle BattlerStats;
};
