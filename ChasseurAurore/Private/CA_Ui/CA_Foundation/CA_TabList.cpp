// Fill out your copyright notice in the Description page of Project Settings.


#include "ChasseurAurore/Public/CA_Ui/CA_Foundation//CA_TabList.h"
#include "ChasseurAurore/Public/CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "Components/horizontalBox.h"


void UCA_TabList::HandleTabCreation_Implementation(FName TabNameID, UCommonButtonBase* TabButton)
{
	Super::HandleTabCreation_Implementation(TabNameID, TabButton);
	
	Container->AddChild(TabButton);
}

void UCA_TabList::HandleTabRemoval_Implementation(FName TabNameID, UCommonButtonBase* TabButton)
{
	Super::HandleTabRemoval_Implementation(TabNameID, TabButton);
	
	Container->RemoveChild(TabButton);
}


