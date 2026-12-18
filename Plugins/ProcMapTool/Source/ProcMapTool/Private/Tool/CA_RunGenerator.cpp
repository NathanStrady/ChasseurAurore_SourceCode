// CA_RunGenerator.cpp
#include "Tool/CA_RunGenerator.h"
#include "Map/MapLayout.h"
#include "Tool/CA_RunConfiguration.h"
#include "Engine/Engine.h"
#include "Tool/CA_RunGeneration.h"
#include "Tool/Settings/CA_RunGeneratorSettings.h"

const UCA_RunConfiguration* UCA_RunGenerator::GetRunConfiguration() const
{
	return UCA_RunGeneratorSettings::Get().RunConfiguration.LoadSynchronous();
}

bool UCA_RunGenerator::ShouldCreateSubsystem(UObject* Outer) const
{
	if (!Super::ShouldCreateSubsystem(Outer)) return false;

	const UWorld* World = Cast<UWorld>(Outer);
	return World && World->IsGameWorld();
}

void UCA_RunGenerator::OnWorldBeginPlay(UWorld& InWorld)
{
	Super::OnWorldBeginPlay(InWorld);
	GenerateRun();
}

bool UCA_RunGenerator::GenerateRun()
{
	const UCA_RunConfiguration* RunConfig = GetRunConfiguration();
	if (!RunConfig || !RunConfig->RunGeneration)
	{
		UE_LOG(LogTemp, Error, TEXT("UCA_RunGenerator::GenerateRun(): run configuration or RunGeneration is null"));
		return false;
	}

	FMapLayout MapLayout;
	if (!RunConfig->RunGeneration->Generate(MapLayout))
	{
		UE_LOG(LogTemp, Error, TEXT("UCA_RunGenerator::GenerateRun(): generation failed"));
		return false;
	}

	const FString MapStr = MapLayout.ToString();
	UE_LOG(LogTemp, Log, TEXT("%s"), *MapStr);
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(-1, 10.f, FColor::Green, MapStr);
	}

	return true;
}