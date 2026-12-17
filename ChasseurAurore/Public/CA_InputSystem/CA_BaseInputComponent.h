// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BaseInputConfig.h"
#include "CA_InputLogs.h"
#include "EnhancedInputComponent.h"
#include "CA_BaseInputComponent.generated.h"

class UCA_BaseInputConfig;


/**
 * Project-specific Enhanced Input component.
 * Adds tag-based binding: instead of referencing a UInputAction directly,
 * actions are looked up by gameplay tag in a UCA_BaseInputConfig.
 */
UCLASS(ClassGroup=(Input), meta=(BlueprintSpawnableComponent))
class CHASSEURAURORE_API UCA_BaseInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()

public:
	
	/**
	 * Binds a native (C++) function to the input action associated with a gameplay tag.
	 * If no action is found for the tag, an error is logged and the binding is skipped.
	 *
	 * @tparam UserClass Type of the object owning the callback.
	 * @tparam FuncType Pointer-to-member-function type of the callback.
	 *
	 * @param InputConfig Config holding the tag -> input action mapping. Must not be null (checked).
	 * @param InputTag Gameplay tag identifying the native input action to bind.
	 * @param TriggerEvent Trigger event that fires the callback (Started, Triggered, Completed...).
	 * @param Object Object on which the callback is invoked.
	 * @param Func Member function called when the event fires.
	 */
	template<class UserClass, typename FuncType>
	void BindNativeAction(const UCA_BaseInputConfig* InputConfig, 
		const FGameplayTag& InputTag,
		ETriggerEvent TriggerEvent, 
		UserClass* Object,
		FuncType Func);
	
};

template <class UserClass, typename FuncType>
void UCA_BaseInputComponent::BindNativeAction(const UCA_BaseInputConfig* InputConfig, const FGameplayTag& InputTag,
	ETriggerEvent TriggerEvent, UserClass* Object, FuncType Func)
{
	checkf(InputConfig, TEXT("%s::BindNativeAction(): InputConfig is invalid."), *GetNameSafe(this));

	// Resolve the tag to its input action. A missing entry is a data/setup error: log it and skip
	// instead of crashing, so the other bindings still go through.
	const UInputAction* const InputAction = InputConfig->FindNativeInputActionByTag(InputTag);
	if (!InputAction)
	{
		UE_LOG(LogCAInput, Error, TEXT("%s::BindNativeAction(): No input action found for tag [%s] in config %s, binding skipped."),
		   *GetNameSafe(this),
		   *InputTag.ToString(),
		   *GetNameSafe(InputConfig));
		return;
	}

	// Standard Enhanced Input binding on the resolved action
	BindAction(InputAction, TriggerEvent, Object, Func);
	UE_LOG(LogCAInput, Verbose, TEXT("%s::BindNativeAction(): Tag [%s] bound to action %s."),
	   *GetNameSafe(this),
	   *InputTag.ToString(),
	   *GetNameSafe(InputAction));
}
