// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_InputSystem/CA_BaseInputConfig.h"

const UInputAction* UCA_BaseInputConfig::FindNativeInputActionByTag(const FGameplayTag& InputTag) const
{
	for (const FBaseInputAction& Action : BaseInputActions)
	{
		if (Action.InputAction && Action.InputTag == InputTag)
		{
			return Action.InputAction;
		}
	}
	
	return nullptr;
}
