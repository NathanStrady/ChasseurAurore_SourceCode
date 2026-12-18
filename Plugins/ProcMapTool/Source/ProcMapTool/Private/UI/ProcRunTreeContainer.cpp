// Fill out your copyright notice in the Description page of Project Settings.

#include "UI/ProcRunTreeContainer.h"
#include "SlateOptMacros.h"
#include "CoreMinimal.h"
#include "HAL/IConsoleManager.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/SWindow.h"

static FAutoConsoleCommand GProcMapTreeTestCmd(
	TEXT("ProcMap.TreeTest"),
	TEXT("Opens a test window with a 4-node run tree"),
	FConsoleCommandDelegate::CreateLambda([]()
	{
		TSharedPtr<FProcRunTreeNode_Data> RootData = MakeShared<FProcRunTreeNode_Data>();
		RootData->SetLabel(INVTEXT("Root"));
		RootData->AddChild(INVTEXT("A"))
			->AddChild(INVTEXT("B"))
			->AddChild(INVTEXT("C"));
		
		RootData->AddChild(INVTEXT("D"));

		FSlateApplication::Get().AddWindow(
			SNew(SWindow)
			.Title(INVTEXT("Tree Test"))
			.ClientSize(FVector2D(800.f, 400.f))
			[
				SNew(SProcRunTreeContainer).Root(RootData)
			]);
	}));

BEGIN_SLATE_FUNCTION_BUILD_OPTIMIZATION



END_SLATE_FUNCTION_BUILD_OPTIMIZATION

TArray<FProcRunTreeNode_LineToDraw> SProcRunTreeContainer::GetLinesToDraw(const FGeometry& InGeometry) const
{
	TArray<FProcRunTreeNode_LineToDraw> Lines;
	Lines.Reserve(FMath::Max(0, NodeWidgets.Num() - 1));
	
	for (const TPair<TSharedPtr<FProcRunTreeNode_Data>, TSharedPtr<SProcRunTreeNode>>& Pair : NodeWidgets)
	{
		FVector2D ParentAbs;
		if (!Pair.Value.IsValid() || !Pair.Value->GetCircleCenterAbsolute(ParentAbs))
		{
			continue;
		}

		const FVector2D Start = InGeometry.AbsoluteToLocal(ParentAbs);

		for (const TSharedPtr<FProcRunTreeNode_Data>& Child : Pair.Key->GetChildren())
		{
			const TSharedPtr<SProcRunTreeNode>* ChildWidget = NodeWidgets.Find(Child);
			FVector2D ChildAbs;
			if (!ChildWidget || !ChildWidget->IsValid() || !(*ChildWidget)->GetCircleCenterAbsolute(ChildAbs))
			{
				continue;
			}

			Lines.Emplace(Start, InGeometry.AbsoluteToLocal(ChildAbs));
		}
	}
	
	return Lines;
}

int32 SProcRunTreeContainer::OnPaint(const FPaintArgs& Args, const FGeometry& AllottedGeometry,
	const FSlateRect& MyCullingRect, FSlateWindowElementList& OutDrawElements, int32 LayerId,
	const FWidgetStyle& InWidgetStyle, bool bParentEnabled) const
{
	const TArray<FProcRunTreeNode_LineToDraw> LinesToDraw = GetLinesToDraw(AllottedGeometry);

	for (const FProcRunTreeNode_LineToDraw& Line : LinesToDraw)
	{
		Line.Draw(OutDrawElements, LayerId, AllottedGeometry);
	}
	
	const int32 MaxLayer = SCompoundWidget::OnPaint(Args, AllottedGeometry, MyCullingRect,
	   OutDrawElements, LayerId + 1, InWidgetStyle, bParentEnabled);

	const int32 ExpectedLineCount = FMath::Max(0, NodeWidgets.Num() - 1);
	if (LinesToDraw.Num() < ExpectedLineCount)
	{
		const_cast<SProcRunTreeContainer*>(this)->Invalidate(EInvalidateWidgetReason::Paint);
	}

	return MaxLayer;
}
