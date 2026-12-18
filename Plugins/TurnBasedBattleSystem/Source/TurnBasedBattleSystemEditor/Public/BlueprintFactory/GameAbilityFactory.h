// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Factories/Factory.h"
#include "GameAbilityFactory.generated.h"

/**
 * 
 */
UCLASS()
class TURNBASEDBATTLESYSTEMEDITOR_API UGameAbilityFactory : public UFactory
{
	GENERATED_BODY()
	
public:
	UGameAbilityFactory(const FObjectInitializer& ObjectInitializer);
	
	virtual FText GetDisplayName() const override;
	virtual uint32 GetMenuCategories() const override;
	
	UPROPERTY(EditAnywhere, Category="GameAbilityBlueprintFactory")
	TEnumAsByte<enum EBlueprintType> BlueprintType;
	
	UPROPERTY(EditAnywhere, Category="GameAbilityBlueprintFactory")
	TSubclassOf<class UCA_GameAbility> ParentClass;
	
	virtual bool ConfigureProperties() override;
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn, FName CallingContext) override;
	virtual UObject* FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags, UObject* Context, FFeedbackContext* Warn) override;
};
