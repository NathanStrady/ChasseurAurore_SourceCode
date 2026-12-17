// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Components/MeshComponent.h"
#include "CA_OutlineComponent.generated.h"


UCLASS(ClassGroup=(Art), meta=(BlueprintSpawnableComponent))
class CHASSEURAURORE_API UCA_OutlineComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Outline")
	void SetHovered(bool bInHovered);

	UFUNCTION(BlueprintCallable, Category = "Outline")
	void SetSelected(bool bInSelected);
	
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif
	
protected:
	UPROPERTY(EditDefaultsOnly, Category = "Outline", meta = (ClampMin = "1", ClampMax = "255"))
	int32 HoveredStencilValue = 2;

	UPROPERTY(EditDefaultsOnly, Category = "Outline", meta = (ClampMin = "1", ClampMax = "255"))
	int32 SelectedStencilValue = 3;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Outline|State")
	bool bHovered = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Outline|State")
	bool bSelected = false;
	
	virtual void OnRegister() override;
	virtual void OnUnregister() override;

private:
	void CollectMeshes();
	void Refresh();

	UPROPERTY(Transient)
	TArray<TObjectPtr<UMeshComponent>> TargetMeshes;
};
