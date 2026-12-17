#pragma once

#include "CoreMinimal.h"
#include "Actions/GridInteractionComponent.h"
#include "CA_BattleSystem/CA_Abilities/CA_GridAbility.h"
#include "Grid/GridPathfinding.h" 
#include "CA_AITypes.generated.h"

class UCA_AIConsideration;
class UCA_GridAbility;
class UCA_BaseGameAbility;
struct FGridActionContext;
class UCA_GameAbility;
class AGridInstance;
class ACA_Monster;
class ACA_Battler;
struct FCA_AIActionRule;

UENUM()
enum class ECA_AITargeting : uint8 
{
	Move,
	Enemy,
	Ally,
	Self
};

USTRUCT(BlueprintType)
struct FCA_AIContext
{
	GENERATED_BODY();
	
	UPROPERTY(BlueprintReadWrite) 
	TObjectPtr<ACA_Monster> Self = nullptr;
	UPROPERTY(BlueprintReadWrite)
	TObjectPtr<AGridInstance> GridInstance = nullptr;
	UPROPERTY(BlueprintReadWrite)
	FGridActionContext GridActionContext;
	UPROPERTY(BlueprintReadWrite)
	TMap<FIntPoint, FTilePathData> Reachable;
	
	UPROPERTY(BlueprintReadWrite)
	TArray<TObjectPtr<ACA_Battler>> Allies = {};
	UPROPERTY(BlueprintReadWrite)
	TArray<TObjectPtr<ACA_Battler>> Enemies = {};
};

USTRUCT()
struct FCA_AICandidate
{
	GENERATED_BODY();
	
	UPROPERTY()
	TObjectPtr<UCA_GridAbility> Ability = nullptr;
	
	UPROPERTY()
	TObjectPtr<ACA_Battler> Target = nullptr;
	
	TArray<FIntPoint> ZoneTiles;
	
	FIntPoint DestinationTile = FIntPoint::NoneValue;
	int32 PathCost = 0; 
	
	bool bIsStay = false;
	float Score = 0.f;
};

USTRUCT(Blueprintable)
struct FCA_AIActionScorer
{
	GENERATED_BODY();
	
	UPROPERTY(EditAnywhere)
	ECA_AITargeting Targeting = ECA_AITargeting::Enemy;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCA_GridAbility> AbilityClass;
	
	UPROPERTY(EditAnywhere, meta=(ClampMin=0))
	float Weight = 1.f;
	
	UPROPERTY(EditAnywhere, Instanced)
	TArray<TObjectPtr<UCA_AIConsideration>> Considerations = {};
};

USTRUCT()
struct FCA_AITelegraph
{
	GENERATED_BODY();
	
	UPROPERTY()
	TSubclassOf<UCA_GridAbility> AbilityClass = nullptr;
	
	FIntPoint TargetTile = FIntPoint::NoneValue;
	TArray<FIntPoint> ZoneTiles;
	
	bool IsSet() const { return IsValid(AbilityClass) && ZoneTiles.Num() > 0; }
	void Reset() { *this = FCA_AITelegraph(); }
};
