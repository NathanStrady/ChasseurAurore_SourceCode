// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EditorUtilityWidget.h"
#include "UI/ProcRunTreeView.h"
#include "ProcRunBuilderWidget.generated.h"

class UDetailsView;
class USinglePropertyView;
class UCA_RunConfiguration;

/**
 * 
 */

//TODO Nathan Strady : Add the run preview refresh. 
//TODO Nathan Strady : Add the node selection for checking on each wagon.
UCLASS()
class PROCMAPTOOLEDITOR_API UProcRunBuilderWidget : public UEditorUtilityWidget
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "ProcRun")
	TObjectPtr<UCA_RunConfiguration> CurrentRun;

protected:
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	TObjectPtr<USinglePropertyView> RunConfigurationProperty;
	
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	TObjectPtr<UDetailsView> RunConfigurationView;
	
	UPROPERTY(BlueprintReadWrite, meta=(BindWidget))
	TObjectPtr<UProcRunTreeView> RunPreview;
	
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	
	UFUNCTION(BlueprintCallable, Category="Run Builder", DisplayName = "Refresh Configuration")
	void RefreshConfiguration();
	
	UFUNCTION(BlueprintCallable, Category="Run Builder", DisplayName = "Refresh Run Preview")
	void RefreshRunPreview();
	
private:
	void InternalRefreshConfiguration() const;
	void InternalRefreshRunPreview() const;
}; 
