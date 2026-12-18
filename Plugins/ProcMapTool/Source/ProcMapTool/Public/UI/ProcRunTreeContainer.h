// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "ProcRunTreeNode.h"
#include "ProcRunTreeTypes.h"
#include "Widgets/SCompoundWidget.h"


struct FProcRunTreeNode_Data;

class PROCMAPTOOL_API SProcRunTreeContainer : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SProcRunTreeContainer)
		: _NodeStyle(nullptr), _SelectedNodeStyle(nullptr)
		, _NodeSize(100.f, 100.f), _LevelSpacing(80.f), _SiblingSpacing(8.f)
		, _LineColor(FLinearColor::White), _LineThickness(2.f), _Orientation(EProcRunTreeOrientation::LeftToRight)
	{}
	SLATE_ARGUMENT(TSharedPtr<FProcRunTreeNode_Data>, Root)
	SLATE_ARGUMENT(const FButtonStyle*, NodeStyle)
	SLATE_ARGUMENT(const FButtonStyle*, SelectedNodeStyle)
	SLATE_ARGUMENT(FVector2D, NodeSize)
	SLATE_ARGUMENT(float, LevelSpacing)
	SLATE_ARGUMENT(float, SiblingSpacing)
	SLATE_ARGUMENT(EProcRunTreeOrientation, Orientation)
	SLATE_ARGUMENT(FLinearColor, LineColor)
	SLATE_ARGUMENT(float, LineThickness)
	SLATE_EVENT(FOnNodeClickedSignature, OnNodeClicked)
	SLATE_END_ARGS()
	
	void Construct(const FArguments& InArgs)
	{
		NodeStyle = InArgs._NodeStyle;
		SelectedNodeStyle = InArgs._SelectedNodeStyle;
		OnNodeClicked = InArgs._OnNodeClicked;
		
		NodeSize = InArgs._NodeSize;
		Orientation = InArgs._Orientation;
		LevelSpacing = InArgs._LevelSpacing;
		SiblingSpacing = InArgs._SiblingSpacing;
		LineColor = InArgs._LineColor;
		LineThickness = InArgs._LineThickness;
		
		SetRoot(InArgs._Root);
	}
	
	void SetRoot(const TSharedPtr<FProcRunTreeNode_Data>& InRoot)
	{
		Root = InRoot;
		Rebuild();
	}
	
	void SetLayout(const FVector2D& InNodeSize, const float InLevelSpacing, const float InSiblingSpacing,
	const FLinearColor& InLineColor, const float InLineThickness, const EProcRunTreeOrientation InOrientation)
	{
		const bool bNeedsRebuild = !NodeSize.Equals(InNodeSize)
			|| LevelSpacing != InLevelSpacing
			|| SiblingSpacing != InSiblingSpacing
			|| Orientation != InOrientation;

		NodeSize = InNodeSize;
		LevelSpacing = InLevelSpacing;
		Orientation = InOrientation;
		SiblingSpacing = InSiblingSpacing;
		LineColor = InLineColor;
		LineThickness = InLineThickness;

		if (bNeedsRebuild)
		{
			Rebuild();
		}
		else
		{
			Invalidate(EInvalidateWidgetReason::Paint); 
		}
	}
	
	void Rebuild()
	{
		NodeWidgets.Reset();
		SelectedNode.Reset();

		if (!Root.IsValid())
		{
			ChildSlot
			[
				SNullWidget::NullWidget
			];
			return;
		}

		ChildSlot
		[
			BuildNode(Root.ToSharedRef())
		];
	}

	
	
	TArray<FProcRunTreeNode_LineToDraw> GetLinesToDraw(const FGeometry& InGeometry) const;
	
	virtual int32 OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry, const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId, const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const override;
	
private:
	TSharedRef<SWidget> BuildNode(const TSharedRef<FProcRunTreeNode_Data>& InData)
	{
		TSharedPtr<SProcRunTreeNode> NodeWidget;
		SAssignNew(NodeWidget, SProcRunTreeNode)
			.Data(InData)
			.NormalStyle(NodeStyle)
			.SelectedStyle(SelectedNodeStyle)
			.NodeSize(NodeSize)
			.OnClicked(this, &SProcRunTreeContainer::HandleNodeClicked);
		NodeWidgets.Add(InData, NodeWidget);

		TArray<TSharedRef<SWidget>> ChildWidgets;
		for (const TSharedPtr<FProcRunTreeNode_Data>& Child : InData->GetChildren())
		{
			if (Child.IsValid())
			{
				ChildWidgets.Add(BuildNode(Child.ToSharedRef()));
			}
		}

		if (Orientation == EProcRunTreeOrientation::LeftToRight)
		{
			TSharedRef<SHorizontalBox> Result = SNew(SHorizontalBox)
				+ SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
				[
					NodeWidget.ToSharedRef()
				];

			if (!ChildWidgets.IsEmpty())
			{
				TSharedRef<SVerticalBox> ChildrenBox = SNew(SVerticalBox);
				for (const TSharedRef<SWidget>& W : ChildWidgets)
				{
					ChildrenBox->AddSlot().AutoHeight().Padding(0.f, SiblingSpacing * 0.5f)[W];
				}
				Result->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(LevelSpacing, 0.f, 0.f, 0.f)
				[
					ChildrenBox
				];
			}
			return Result;
		} else
		{
			TSharedRef<SVerticalBox> Result = SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Center)
				[
					NodeWidget.ToSharedRef()
				];

			if (!ChildWidgets.IsEmpty())
			{
				TSharedRef<SHorizontalBox> ChildrenBox = SNew(SHorizontalBox);
				for (const TSharedRef<SWidget>& W : ChildWidgets)
				{
					ChildrenBox->AddSlot().AutoWidth().VAlign(VAlign_Top).Padding(SiblingSpacing * 0.5f, 0.f)[W];
				}
				Result->AddSlot().AutoHeight().HAlign(HAlign_Center).Padding(0.f, LevelSpacing, 0.f, 0.f)
				[
					ChildrenBox
				];
			}
			return Result;
		}
	}
	
	void HandleNodeClicked(const TSharedPtr<FProcRunTreeNode_Data>& InData)
	{
		if (const TSharedPtr<SProcRunTreeNode>* Prev = NodeWidgets.Find(SelectedNode))
		{
			(*Prev)->SetSelected(false);
		}

		SelectedNode = InData;

		if (const TSharedPtr<SProcRunTreeNode>* Next = NodeWidgets.Find(InData))
		{
			(*Next)->SetSelected(true);
		}

		OnNodeClicked.ExecuteIfBound(InData);
	}
	
	TSharedPtr<FProcRunTreeNode_Data> Root;
	TSharedPtr<FProcRunTreeNode_Data> SelectedNode;
	TMap<TSharedPtr<FProcRunTreeNode_Data>, TSharedPtr<SProcRunTreeNode>> NodeWidgets;

	const FButtonStyle* NodeStyle = nullptr;
	const FButtonStyle* SelectedNodeStyle = nullptr;
	EProcRunTreeOrientation Orientation = EProcRunTreeOrientation::LeftToRight;
	FVector2D NodeSize = FVector2D(100.f, 100.f);
	float LevelSpacing = 80.f;
	float SiblingSpacing = 8.f;
	FLinearColor LineColor = FLinearColor::White;
	float LineThickness = 2.f;

	FOnNodeClickedSignature OnNodeClicked;
};
