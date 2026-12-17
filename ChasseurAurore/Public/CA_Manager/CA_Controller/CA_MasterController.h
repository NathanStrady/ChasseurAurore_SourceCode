// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_InputSystem/CA_BaseInputConfig.h"
#include "GameFramework/PlayerController.h"
#include "CA_MasterController.generated.h"


class UInputMappingContext;
class UCA_BaseInputComponent;
class UCommonActivatableWidget;
class UCA_PrimaryRoot;
class UGridInteractionComponent;

UCLASS()
class CHASSEURAURORE_API ACA_MasterController : public APlayerController
{
	GENERATED_BODY()
	
public:
	ACA_MasterController(const FObjectInitializer& ObjectInitializer);
	
	UFUNCTION(BlueprintPure, Category = "UI")
	UCA_PrimaryRoot* GetRootLayout();

protected:
	/** Called once with the typed input component. Override and call Super to add binds. */
	virtual void InitializePlayerInput(UCA_BaseInputComponent* Input);
	
	/** Adds a mapping context to the local player. Returns false if it could not be added. */
	bool AddMappingContext(const UInputMappingContext* Context, int32 Priority);

	/** Removes a mapping context from the local player. */
	void RemoveMappingContext(const UInputMappingContext* Context);
	
	virtual void SetupInputComponent() override;
	virtual void BeginPlay() override;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, DisplayName="Battle Selection Component");
	TObjectPtr<UInputComponent> BaseInputComponent;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UCA_PrimaryRoot> RootLayoutClass;
	
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UCommonActivatableWidget> HUDClass;
	
private:
	UPROPERTY(Transient)
	TObjectPtr<UCA_PrimaryRoot> RootLayout;
};
