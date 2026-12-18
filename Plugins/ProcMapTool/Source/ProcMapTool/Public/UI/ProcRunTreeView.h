// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "ProcRunTreeContainer.h"
#include "ProcRunTreeNode.h"
#include "ProcRunTreeTypes.h"
#include "ProcRunTreeView.generated.h"

UCLASS()
class PROCMAPTOOL_API UProcRunTreeView : public UWidget
{
	GENERATED_BODY()
	
public:
	UProcRunTreeView();
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style")
	FButtonStyle NodeStyle;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style")
	FButtonStyle SelectedNodeStyle;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Style")
	FVector2D NodeSize = FVector2D(100.f, 100.f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Layout")
	EProcRunTreeOrientation TreeOrientation = EProcRunTreeOrientation::LeftToRight;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Layout")
	float LevelSpacing = 80.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Layout")
	float SiblingSpacing = 16.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lines")
	FLinearColor LineColor = FLinearColor::White;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Lines")
	float LineThickness = 2.f;
	
	void SetRoot(const TSharedPtr<FProcRunTreeNode_Data>& InRoot);

	virtual void SynchronizeProperties() override;
	virtual void ReleaseSlateResources(bool bReleaseChildren) override;
	
#if WITH_EDITOR
	virtual const FText GetPaletteCategory() override { return NSLOCTEXT("ProcMap", "Cat", "ProcMap"); }
#endif

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	void HandleNodeClicked(const TSharedPtr<FProcRunTreeNode_Data>& InData);

	TSharedPtr<FProcRunTreeNode_Data> Root;
	TSharedPtr<SProcRunTreeContainer> MyTree;
};
