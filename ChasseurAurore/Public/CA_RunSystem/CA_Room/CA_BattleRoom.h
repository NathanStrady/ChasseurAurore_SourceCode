// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Room.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "Component/ActorGridMovementComponent.h"
#include "Grid/GridInstance.h"
#include "CA_BattleRoom.generated.h"

enum class EGridMovementType : uint8;
class ACA_Battler;
class UCA_BattleManager;
class UCA_Battle;

USTRUCT(BlueprintType)
struct FDebugBattlerSpawn
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	TSubclassOf<ACA_Battler> BattlerClass;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="3"))
	int32 X = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, meta=(ClampMin="1", ClampMax="11"))
	int32 Y = 0;

	FIntPoint ToIntPoint() const { return FIntPoint(X, Y); }
};

UCLASS(DisplayName="Battle Room")
class CHASSEURAURORE_API ACA_BattleRoom : public ACA_Room
{
	GENERATED_BODY()

public:
	ACA_BattleRoom();

	UFUNCTION(BlueprintPure, Category="Room | Battle Room")
	AGridInstance* GetGrid() const { return Grid; }

	virtual void OnConstruction(const FTransform& Transform) override;

#if WITH_EDITOR
	virtual void PostEditMove(bool bFinished) override;
#endif

protected:
	/** Placement of this component (relative to the room) defines the grid center and yaw. Grid settings live on the child actor template. */
	UPROPERTY(VisibleAnywhere, Category="Room | Battle Room")
	TObjectPtr<UChildActorComponent> ChildActor_GridComponent;

	UPROPERTY(BlueprintReadOnly, Category="Room | Battle Room")
	TObjectPtr<AGridInstance> Grid;
	
	UPROPERTY(EditDefaultsOnly, Category="Debug | Survivors")
	TArray<FDebugBattlerSpawn> DebugSurvivorSpawns;

	UPROPERTY(EditDefaultsOnly, Category="Debug | Monsters")
	TArray<FDebugBattlerSpawn> DebugMonsterSpawns;
	
	
	UPROPERTY(EditAnywhere, Category="Battle | Movement")
	FPathMovementParams WalkMovementParams;

	UPROPERTY(EditAnywhere, Category="Battle | Movement")
	FPathMovementParams PushMovementParams;

	UFUNCTION(BlueprintCallable, Category="Room | Battle Room")
	void StartEncounter();
 
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	


private:
	void SpawnBattlers(const TArray<FDebugBattlerSpawn>& Spawns, TArray<ACA_Battler*>& OutBattlers, TMap<ACA_Battler*, FIntPoint>& OutSpawnTiles) const;
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_BattleManager> BattleManager;
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_Battle> ActiveBattle;

#if WITH_EDITOR
	void PreviewGrid();
#endif

	UFUNCTION()
	void InternalBattleCreated(UCA_Battle* Battle);

	UFUNCTION()
	void InternalBattleDestroyed(UCA_Battle* Battle);

	
	UFUNCTION()
	void InternalBattlerAdded(ACA_Battler* Battler, const FIntPoint& Index);
	
	UFUNCTION()
	void InternalBattlerMoved(const ACA_Battler* Battler, const FMovementResult& MovementResult);
	
	UFUNCTION()
	void InternalBattlerRemoved(ACA_Battler* Battler);

};