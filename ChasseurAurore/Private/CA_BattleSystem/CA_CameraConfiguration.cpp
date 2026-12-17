// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_CameraConfiguration.h"

UCA_CameraConfiguration::UCA_CameraConfiguration(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	AngleDirectionPresets.Add(
		ECA_CameraAngleDirection::Center,
		FCA_CameraAnglePreset(
			-35.f,
			0.f
		)
	);
}
