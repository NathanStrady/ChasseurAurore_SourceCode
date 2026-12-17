// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_BattleResources.h"

#include "CommonTextBlock.h"
#include "CA_Utils/CA_Save/CA_PlayerState.h"
#include "Components/ProgressBar.h"

void UCA_BattleResources::NativeConstruct()
{
	Super::NativeConstruct();
	
	// To change all the structure later
	
	if (ACA_PlayerState* PS = GetOwningPlayerState<ACA_PlayerState>())
	{
		PlayerState = PS;
		SparksChangedHandle = PS->OnSparksChanged.AddUObject(this, &UCA_BattleResources::HandleSparksChanged);
		HandleSparksChanged(PS->GetSparks(), PS->GetMaxSparks());
	}
}

void UCA_BattleResources::NativeDestruct()
{
	if (ACA_PlayerState* PS = PlayerState.Get())
	{
		PS->OnSparksChanged.Remove(SparksChangedHandle);
	}
	SparksChangedHandle.Reset();

	Super::NativeDestruct();
}

FText UCA_BattleResources::GetSparkAmountText() const
{
	if (ACA_PlayerState* PS = PlayerState.Get())
	{
		return FText::Format(NSLOCTEXT("Spark", "SparkAmount", "{0}/{1}"),
			PlayerState->GetSparks(), PlayerState->GetMaxSparks());
	}
	return SparkText->Text;
}

void UCA_BattleResources::HandleSparksChanged(int32 Current, int32 Max)
{
	if (EclatsRemains)
	{
		EclatsRemains->SetPercent(Max > 0 ? static_cast<float>(Current) / Max : 0.f);
		SparkText->SetText(GetSparkAmountText());
	}
}
