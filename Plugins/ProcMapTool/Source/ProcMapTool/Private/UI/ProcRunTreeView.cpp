// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/ProcRunTreeView.h"

UProcRunTreeView::UProcRunTreeView()
{
	NodeStyle = FAppStyle::Get().GetWidgetStyle<FButtonStyle>("Button");
	SelectedNodeStyle = FAppStyle::Get().GetWidgetStyle<FButtonStyle>("PrimaryButton");
}

void UProcRunTreeView::SetRoot(const TSharedPtr<FProcRunTreeNode_Data>& InRoot)
{
	Root = InRoot;
	TakeWidget();
	RebuildWidget();
}

void UProcRunTreeView::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	if (MyTree.IsValid())
	{
		MyTree->SetLayout(NodeSize, LevelSpacing, SiblingSpacing, LineColor, LineThickness, TreeOrientation);
	}
}

void UProcRunTreeView::ReleaseSlateResources(bool bReleaseChildren)
{
	Super::ReleaseSlateResources(bReleaseChildren);
	MyTree.Reset();
}

TSharedRef<SWidget> UProcRunTreeView::RebuildWidget()
{
	TSharedPtr<FProcRunTreeNode_Data> TreeRoot = Root;

	
#if WITH_EDITOR
	if (!TreeRoot.IsValid() && IsDesignTime())
	{
		TreeRoot = MakeShared<FProcRunTreeNode_Data>();
		TreeRoot->SetLabel(INVTEXT("R"));
		TreeRoot->AddChild(INVTEXT("A"))->AddChild(INVTEXT("C"));
		TreeRoot->AddChild(INVTEXT("B"))->AddChild(INVTEXT("D"));
		TreeRoot->AddChild(INVTEXT("E"));
	}
#endif
	
	if (!TreeRoot.IsValid())
	{
		return SNew(SSpacer);
	}
	
	MyTree = SNew(SProcRunTreeContainer)
		.Root(TreeRoot)
		.NodeStyle(&NodeStyle)
		.SelectedNodeStyle(&SelectedNodeStyle)
		.NodeSize(NodeSize)
		.LevelSpacing(LevelSpacing)
		.SiblingSpacing(SiblingSpacing)
		.LineColor(LineColor)
		.LineThickness(LineThickness)
		.OnNodeClicked(BIND_UOBJECT_DELEGATE(FOnNodeClickedSignature, HandleNodeClicked));

	return MyTree.ToSharedRef();
}

void UProcRunTreeView::HandleNodeClicked(const TSharedPtr<FProcRunTreeNode_Data>& InData)
{

}
