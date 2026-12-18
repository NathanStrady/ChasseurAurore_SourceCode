#include "Effects/CA_GameEffect.h"
#include "Components/CA_AbilitySystemComponent.h"

UCA_GameEffect::UCA_GameEffect(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

bool UCA_GameEffect::CanApplyTo(const UCA_AbilitySystemComponent* Target) const
{
	if (!Target)
	{
		return false;
	}
	return ApplicationBlockedTags.IsEmpty() || !Target->HasAnyMatchingGameplayTags(ApplicationBlockedTags);
}

float UCA_GameEffect::CalculateModifier(const float OldValue) const
{
	const float Magnitude = Modifier.ModifierMagnitude;
	switch (Modifier.Operator)
	{
		case Add:      
			return OldValue + Magnitude;
			
		case Multiply: 
			return OldValue * Magnitude;
			
		case Quotient: 
			return FMath::IsNearlyZero(Magnitude) ? OldValue : OldValue / Magnitude;
		default:       
			return OldValue;
	}
}