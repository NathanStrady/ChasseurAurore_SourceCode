// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "SlateBasics.h"
#include "SlateExtras.h"

class SProcRunTreeNode;


struct FProcRunTreeNode_LineToDraw
{
	FProcRunTreeNode_LineToDraw() = default;

	FProcRunTreeNode_LineToDraw(const FVector2D& InPointA, const FVector2D& InPointB,
		const float InThickness = 2.f, const FColor& InColor = FColor::White)
		: PointA(InPointA)
		, PointB(InPointB)
		, Thickness(InThickness)
		, Color(InColor)
	{
	}
	
	
	const FVector2D& GetPointA() const { return PointA; }
	const FVector2D& GetPointB() const { return PointB; }
	float GetThickness() const { return Thickness; }
	const FColor& GetColor() const { return Color; }
	
	void Draw(FSlateWindowElementList& OutDrawElements, const int32 LayerId, const FGeometry& InGeometry) const
	{
		FSlateDrawElement::MakeLines(
		   OutDrawElements,
		   LayerId,
		   InGeometry.ToPaintGeometry(),
		   TArray<FVector2D>{ PointA, PointB },
		   ESlateDrawEffect::None,
		   FLinearColor(Color),
		   true,
		   Thickness);
	}
	
protected:
	FVector2D PointA;
	FVector2D PointB;
	float Thickness;
	FColor Color = FColor::White;
};

struct FProcRunTreeNode_Data : TSharedFromThis<FProcRunTreeNode_Data>
{
	friend class SProcRunTreeNode;
	
	FText GetLabel() const { return Label; }
	void SetLabel(const FText& InLabel) { Label = InLabel; }
	TArray<TSharedPtr<FProcRunTreeNode_Data>> GetChildren() const { return Children; }
	TWeakPtr<FProcRunTreeNode_Data> GetParent() const { return Parent; }

	TSharedRef<FProcRunTreeNode_Data> AddChild(const FText& InLabel)
	{
		TSharedRef<FProcRunTreeNode_Data> Child = MakeShared<FProcRunTreeNode_Data>();
		Child->Label = InLabel;
		Child->Parent = AsShared();
		Children.Add(Child);
		return Child;
	}
	
protected:
	FText Label;
	TArray<TSharedPtr<FProcRunTreeNode_Data>> Children;
	TWeakPtr<FProcRunTreeNode_Data> Parent;
	
};

DECLARE_DELEGATE_OneParam(FOnNodeClickedSignature, const TSharedPtr<FProcRunTreeNode_Data>&);

class PROCMAPTOOL_API SProcRunTreeNode : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SProcRunTreeNode)
		: _NormalStyle(nullptr), _SelectedStyle(nullptr), _NodeSize(100.f, 100.f)
	{}
		SLATE_ARGUMENT(TSharedPtr<FProcRunTreeNode_Data>, Data)
		SLATE_ARGUMENT(const FButtonStyle*, NormalStyle)
		SLATE_ARGUMENT(const FButtonStyle*, SelectedStyle)
		SLATE_ARGUMENT(FVector2D, NodeSize)
		SLATE_EVENT(FOnNodeClickedSignature, OnClicked)
	SLATE_END_ARGS()

	void Construct(const FArguments& InArgs)
	{
		Data = InArgs._Data;
		OnClicked = InArgs._OnClicked;

		NormalStyle = InArgs._NormalStyle
			? InArgs._NormalStyle
			: &FAppStyle::Get().GetWidgetStyle<FButtonStyle>("Button");
		SelectedStyle = InArgs._SelectedStyle ? InArgs._SelectedStyle : NormalStyle;

		if (!Data.IsValid())
		{
			return;
		}

		ChildSlot
		[
			SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			[
				SAssignNew(CircleBox, SBox)
				.WidthOverride(InArgs._NodeSize.X)
				.HeightOverride(InArgs._NodeSize.Y)
				[
					SAssignNew(Button, SButton)
					.ButtonStyle(NormalStyle)
					.HAlign(HAlign_Center)
					.VAlign(VAlign_Center)
					.OnClicked(this, &SProcRunTreeNode::HandleClicked)
					[
						SNew(STextBlock)
						.Text(Data->GetLabel())
						.Justification(ETextJustify::Center)
					]
				]
			]
		];
	}

	const TSharedPtr<FProcRunTreeNode_Data>& GetData() const { return Data; }
	bool GetCircleCenterAbsolute(FVector2D& OutCenter) const;

	void SetSelected(const bool bInSelected)
	{
		bSelected = bInSelected;
		if (Button.IsValid())
		{
			Button->SetButtonStyle(bSelected ? SelectedStyle : NormalStyle);
		}
	}
	
	bool IsSelected() const { return bSelected; }

private:
	FReply HandleClicked() const
	{
		OnClicked.ExecuteIfBound(Data);
		return FReply::Handled();
	}

	FOnNodeClickedSignature OnClicked;

	TSharedPtr<FProcRunTreeNode_Data> Data;
	TSharedPtr<SBox> CircleBox;
	TSharedPtr<SButton> Button;

	const FButtonStyle* NormalStyle = nullptr;
	const FButtonStyle* SelectedStyle = nullptr;

	bool bSelected = false;
};
