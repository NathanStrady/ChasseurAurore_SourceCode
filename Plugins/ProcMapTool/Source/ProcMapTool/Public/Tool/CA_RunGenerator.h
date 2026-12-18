// CA_RunGenerator.h
#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "CA_RunGenerator.generated.h"

class UCA_RunConfiguration;

UCLASS()
class UCA_RunGenerator : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual bool ShouldCreateSubsystem(UObject* Outer) const override;
	virtual void OnWorldBeginPlay(UWorld& InWorld) override;
	bool GenerateRun();


private:
	const UCA_RunConfiguration* GetRunConfiguration() const;
};