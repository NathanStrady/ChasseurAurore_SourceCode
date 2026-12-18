// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GridControllerTest.generated.h"

/**
 * 
 */
UCLASS()
class GRIDSYSTEM_API AGridControllerTest : public APlayerController
{
	GENERATED_BODY()
	
public:
	AGridControllerTest(const FObjectInitializer& InitializerModule);
	

	virtual void Tick(float DeltaSeconds) override;
protected:
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TObjectPtr<class UGridInteractionComponent> GridInteractionComponent;
	
	virtual void BeginPlay() override;
};
