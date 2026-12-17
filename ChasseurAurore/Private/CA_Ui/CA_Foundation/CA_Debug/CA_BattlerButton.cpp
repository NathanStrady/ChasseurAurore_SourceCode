#include "CA_Ui/CA_Foundation/CA_Debug/CA_BattlerButton.h"

#include "CommonLazyImage.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"

UCA_BattlerButton::UCA_BattlerButton()
{
	bSelectable = true;
	bToggleable = true;
}

void UCA_BattlerButton::NativePreConstruct()
{
	Super::NativePreConstruct();
	if (!BattlerButton_Image || !BattlerDefinition)
	{
		return;
	}
	
	if (BattlerDefinition && BattlerButton_Image && BattlerDefinition->BattlerPortrait.GetResourceObject())
	{
		BattlerButton_Image->SetBrush(BattlerDefinition->BattlerPortrait);
	}
}
