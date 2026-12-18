// Fill out your copyright notice in the Description page of Project Settings.


#include "DeveloperSettings/GridSettings.h"
#include "Grid/GridMeshInstance.h"

UGridSettings::UGridSettings()
{
	CategoryName = TEXT("Plugins");
	GridMeshInstanceClass = AGridMeshInstance::StaticClass();
}
