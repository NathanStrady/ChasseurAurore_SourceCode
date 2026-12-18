// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ProcRunBuilderWidget.h"

#include "Components/DetailsView.h"
#include "Components/SinglePropertyView.h"
#include "Tool/CA_RunConfiguration.h"

void UProcRunBuilderWidget::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	if (RunConfigurationProperty)
	{
		RunConfigurationProperty->SetObject(this);
		RunConfigurationProperty->SetPropertyName(GET_MEMBER_NAME_CHECKED(UProcRunBuilderWidget, CurrentRun));
	}
}

void UProcRunBuilderWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

void UProcRunBuilderWidget::RefreshConfiguration()
{
	InternalRefreshConfiguration();
}

void UProcRunBuilderWidget::RefreshRunPreview()
{
	InternalRefreshRunPreview();
}

void UProcRunBuilderWidget::InternalRefreshConfiguration() const
{
	if (RunConfigurationView)
	{
		RunConfigurationView->SetObject(CurrentRun);
	}
}

void UProcRunBuilderWidget::InternalRefreshRunPreview() const
{
	if (RunPreview)
	{
		
	}
}
