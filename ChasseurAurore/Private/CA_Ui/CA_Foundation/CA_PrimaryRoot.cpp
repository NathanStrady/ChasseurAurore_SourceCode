// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Foundation/CA_PrimaryRoot.h"

#include "ChasseurAurore/Public/CA_Utils/CABaseTags.h"
#include "CommonActivatableWidget.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

void UCA_PrimaryRoot::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	
	auto AddLayer = [this](FGameplayTag Tag, UCommonActivatableWidgetContainerBase* Layer)
	{
		if (ensureMsgf(Layer, TEXT("UCA_PrimaryRoot: missing layer %s in WBP"), *Tag.ToString()))
		{
			Layers.Add(Tag, Layer);
		}
	};
	
	AddLayer(TAG_UI_Layer_GameLayer, GameLayer);
	AddLayer(TAG_UI_Layer_GameMenu, GameMenuLayer);
	AddLayer(TAG_UI_Layer_Menu, MenuLayer);
	AddLayer(TAG_UI_Layer_Modals, ModalLayer);
	AddLayer(TAG_UI_Layer_Debug, DebugLayer);
	AddLayer(TAG_UI_Layer_Tooltip, TooltipLayer);
}

UCommonActivatableWidget* UCA_PrimaryRoot::PushToLayer(FGameplayTag LayerTag,
	TSubclassOf<UCommonActivatableWidget> WidgetClass)
{
	if (!WidgetClass) { return nullptr; }
	
	if (TObjectPtr<UCommonActivatableWidgetContainerBase>* Stack = Layers.Find(LayerTag))
	{
		return (*Stack)->AddWidget(WidgetClass);
	}
	
	UE_LOG(LogTemp, Warning, TEXT("UCA_PrimaryRoot: unknown layer %s"), *LayerTag.ToString());
	return nullptr;
}

void UCA_PrimaryRoot::RemoveFromLayer(UCommonActivatableWidget* Widget)
{
	if (!Widget) { return; }

	for (auto& Pair : Layers)
	{
		if (Pair.Value)
		{
			Pair.Value->RemoveWidget(*Widget);
		}
	}
}

