// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_UIFunctionLib.h"

#include "Kismet/GameplayStatics.h"
#include "CommonActivatableWidget.h"
#include "GameplayTagContainer.h"
#include "CA_Manager/CA_Controller/CA_MasterController.h"
#include "CA_Ui/CA_Foundation/CA_PrimaryRoot.h"

/**
 * Push the desired content inside the desired layer of a stack
 * @param WorldContextObject The object who owns the primary layout
 * @param LayerTag The tag of the layer you want to push your content
 * @param Content The common activatable widget you want to push in the primary layout
 * @return 
 */
UCommonActivatableWidget* UCA_UIFunctionLib::PushContentToLayer(const UObject* WorldContextObject,
                                                                FGameplayTag LayerTag, TSubclassOf<UCommonActivatableWidget> Content)
{
	if (ACA_MasterController* PC = Cast<ACA_MasterController>(UGameplayStatics::GetPlayerController(WorldContextObject, 0)))
	{
		if (UCA_PrimaryRoot* Layout = PC->GetRootLayout())
		{
			return Layout->PushToLayer(LayerTag, Content);
		}
		UE_LOG(LogTemp, Warning, TEXT("Couldn't find layout"))
	}
	return nullptr;
}
