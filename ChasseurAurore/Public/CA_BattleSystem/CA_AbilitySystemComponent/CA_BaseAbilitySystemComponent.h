// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CA_AbilitySystemComponent.h"
#include "CA_BaseAbilitySystemComponent.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTurnStartedSignature);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class CHASSEURAURORE_API UCA_BaseAbilitySystemComponent : public UCA_AbilitySystemComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UCA_BaseAbilitySystemComponent(const FObjectInitializer& ObjectInitializer);

protected:
	

};
