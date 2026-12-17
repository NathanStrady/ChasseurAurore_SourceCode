// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Foundation//CA_BaseListEntry.h"

#include "MVVMSubsystem.h"
#include "MVVMViewModelBase.h"
#include "View/MVVMView.h"

void UCA_BaseListEntry::NativeOnListItemObjectSet(UObject* ListItemObject)
{
	IUserObjectListEntry::NativeOnListItemObjectSet(ListItemObject);
	
	if (UMVVMViewModelBase* VM = Cast<UMVVMViewModelBase>(ListItemObject))
	{
		if (UMVVMView* View = UMVVMSubsystem::GetViewFromUserWidget(this))
		{
			View->SetViewModel(TEXT("ViewModel"), VM);
		}
	}
}

void UCA_BaseListEntry::NativeOnItemSelectionChanged(bool bIsSelected)
{
	IUserObjectListEntry::NativeOnItemSelectionChanged(bIsSelected);
}
