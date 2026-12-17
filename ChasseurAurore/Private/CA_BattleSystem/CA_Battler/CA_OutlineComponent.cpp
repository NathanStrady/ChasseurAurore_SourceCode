// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Battler/CA_OutlineComponent.h"



void UCA_OutlineComponent::SetHovered(bool bInHovered)
{
	if (bHovered != bInHovered)
	{
		bHovered = bInHovered;
		Refresh();
	}
}

void UCA_OutlineComponent::SetSelected(bool bInSelected)
{
	if (bSelected != bInSelected)
	{
		bSelected = bInSelected;
		Refresh();
	}
}

void UCA_OutlineComponent::OnRegister()
{
	Super::OnRegister();
	CollectMeshes();
	Refresh();
}

void UCA_OutlineComponent::OnUnregister()
{
	bHovered = false;
	bSelected = false;
	Refresh();
	TargetMeshes.Reset();
	Super::OnUnregister();
}

#if WITH_EDITOR
void UCA_OutlineComponent::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	if (TargetMeshes.IsEmpty())
	{
		CollectMeshes();
	}
	Refresh();
}
#endif

void UCA_OutlineComponent::CollectMeshes()
{
	TargetMeshes.Reset();

	if (const AActor* Owner = GetOwner())
	{
		Owner->ForEachComponent<UMeshComponent>(false,
			[this](UMeshComponent* Mesh)
			{
				TargetMeshes.Add(Mesh);
			});
	}
}

void UCA_OutlineComponent::Refresh()
{
	const bool bShowOutline = bHovered || bSelected;
	const int32 Stencil = bSelected ? SelectedStencilValue : HoveredStencilValue;
	for (UMeshComponent* Mesh : TargetMeshes)
	{
		if (!IsValid(Mesh))
		{
			continue;
		}

		Mesh->SetRenderCustomDepth(bShowOutline);
		if (bShowOutline)
		{
			Mesh->SetCustomDepthStencilValue(Stencil);
		}
	}
}


