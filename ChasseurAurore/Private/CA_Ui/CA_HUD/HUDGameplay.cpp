// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_HUD/HUDGameplay.h"

#include "CA_Manager/CA_Controller/CA_MasterController.h"
#include "CA_Ui/CA_ViewModels/CA_UnitVM.h"
#include "CA_Ui/CA_ViewModels/CA_SkillBarViewModel.h"
#include "CA_Ui/CA_Foundation/CA_PrimaryRoot.h"
#include "CA_Ui/CA_ViewModels/CA_TrainVM.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_TrainMovementUI.h"
#include "CA_Ui/CA_Foundation/CA_HUDWidget.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_BattlerAbilitiesUI.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_EndCycleButton.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattleController.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_Utils/CABaseTags.h"
#include "CommonActivatableWidget.h"
#include "Blueprint/UserWidget.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_EndBattlerTurnButton.h"
#include "View/MVVMView.h"

void AHUDGameplay::BeginPlay()
{
	Super::BeginPlay();
	
	APlayerController* PC = GetOwningPlayerController(); 
	check(PC != nullptr);
	
	ACA_BattleController* ACA_PC = Cast<ACA_BattleController>(PC);
	if (!ensureMsgf(ACA_PC, TEXT("HUD: PlayerController is not ACA_BattleController")))
	{
		return;
	}

	UCA_PrimaryRoot* RootLayout = ACA_PC->GetRootLayout();
	if (!ensureMsgf(RootLayout, TEXT("HUD: RootLayout is null (class not cooked/loaded, or created after HUD BeginPlay)")))
	{
		return;
	}
	HUDWidget = RootLayout->PushToLayer(TAG_UI_Layer_GameLayer, CommonHUDWidgetClass);
	WidgetHUD = Cast<UCA_HUDWidget>(HUDWidget);
	
	if (UCA_BattlerSelectionComponent* Comp = PC->FindComponentByClass<UCA_BattlerSelectionComponent>())
	{
		SelectionComponent = Comp;
		Comp->OnSelectedBattlerChanged.AddUObject(this, &AHUDGameplay::OnChosenBattlerChanged);
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("HUD: no BattlerSelectionComponent on the player controller"));
	}
	
	UMVVMView* MVVMView = HUDWidget->GetExtension<UMVVMView>();
	check(MVVMView != nullptr);
	
	UnitViewModel = NewObject<UCA_UnitVM>(this);
	MVVMView->SetViewModelByClass(UnitViewModel);
	
	SkillBarVM = NewObject<UCA_SkillBarViewModel>(this);
	MVVMView->SetViewModelByClass(SkillBarVM);
	
	TrainVM = NewObject<UCA_TrainVM>(this);
	if (UCA_TrainMovementUI* TrainUI = WidgetHUD ? WidgetHUD->GetTrainMovementUI() : nullptr)
	{
		if (UMVVMView* TrainView = TrainUI->GetExtension<UMVVMView>())
		{
			TrainView->SetViewModelByClass(TrainVM);
		}
	}

	if (UCA_BattleManager* Manager = GetWorld()->GetSubsystem<UCA_BattleManager>())
	{
		BattleManager = Manager;
		TrainVM->BindToBattleManager(Manager);
		if (WidgetHUD)
		{
			if (auto* B = WidgetHUD->GetEndCycleButton())
			{
				B->BindToBattleManager(Manager);
			}
			if (auto* B = WidgetHUD->GetEndBattlerTurnButton())
			{
				B->BindToBattleManager(Manager);
			}
		}
	}
}

void AHUDGameplay::AddAllEvent(ACA_Battler* Battler) const
{
	if (IsValid(Battler))
	{
		Battler->GetCurrentHPUpdated().AddDynamic(this, &ThisClass::OnHealthUpdated);
		Battler->GetMaxHPUpdated().AddDynamic(this, &ThisClass::OnMaxHealthUpdated);
		//UnitViewModel->SetBattlerDefinition(Battler->GetBattlerDefinition());
	}
}

void AHUDGameplay::RemoveAllEvent(ACA_Battler* Battler) const
{
	if (IsValid(Battler))
	{
		Battler->GetCurrentHPUpdated().RemoveAll(this);
		Battler->GetMaxHPUpdated().RemoveAll(this);
		//UnitViewModel->SetBattlerDefinition(nullptr);
	}
}

void AHUDGameplay::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	RemoveAllEvent(CurrentBattler);
	CurrentBattler = nullptr;

	if (SelectionComponent.IsValid())
	{
		SelectionComponent->OnSelectedBattlerChanged.RemoveAll(this);
	}

	if (IsValid(SkillBarVM))
	{
		SkillBarVM->InitializeWithBattler(nullptr);
	}
	SkillBarVM = nullptr;

	if (TrainVM)
	{
		TrainVM->Unbind();
	}
	TrainVM = nullptr;
	
	if (IsValid(WidgetHUD))
	{
		if (UCA_EndCycleButton* EndCycle = WidgetHUD->GetEndCycleButton())
		{
			EndCycle->Unbind();
		}
		if (UCA_EndBattlerTurnButton* EndTurn = WidgetHUD->GetEndBattlerTurnButton())
		{
			EndTurn->Unbind();
		}
	}

	
	if (IsValid(HUDWidget))
	{
		if (ACA_MasterController* MC = Cast<ACA_MasterController>(GetOwningPlayerController()))
		{
			if (UCA_PrimaryRoot* Root = MC->GetRootLayout())
			{
				Root->RemoveFromLayer(HUDWidget);
			}
		}
	}
	HUDWidget = nullptr;
	WidgetHUD = nullptr;

	UnitViewModel = nullptr;

	Super::EndPlay(EndPlayReason);
}

void AHUDGameplay::OnChosenBattlerChanged(ACA_Battler* OldBattler, ACA_Battler* NewBattler)
{
	if (IsValid(OldBattler))
	{
		RemoveAllEvent(OldBattler);
	}
	
	WidgetHUD->GetBattlerAbilitiesUI()->ClearAbilityButtons();
	
	CurrentBattler = NewBattler;
	
	if (!IsValid(NewBattler))
	{
		//UnitViewModel->SetBattlerDefinition(nullptr);
		UnitViewModel->SetBattlerTempName(nullptr);
		OnHealthUpdated(0.f);
		OnMaxHealthUpdated(0.f);
		WidgetHUD->GetEndCycleButton()->SetIsInteractionEnabled(true);
		if (OldBattler != nullptr)
		{
			WidgetHUD->PlayAnimation(WidgetHUD->GetHideBattlerUI());
		}
		return;
	}
	
	// If the New Battler isn't null, we will subscribe the battler to the hp updates and create the skills
	
	AddAllEvent(NewBattler);
	NewBattler->UpdateHealth();
	//UnitViewModel->SetBattlerDefinition(NewBattler->GetBattlerDefinition());
	UnitViewModel->SetBattlerTempName(NewBattler);
	WidgetHUD->PlayAnimation(WidgetHUD->GetRevealBattlerUI());
	WidgetHUD->GetEndCycleButton()->SetIsInteractionEnabled(false);
	
	if (SkillBarVM != nullptr)
	{
		if (NewBattler->GetBattlerType().MatchesTag(CA_BattlerTags::Battler_Type_Survivor))
		{
			SkillBarVM->InitializeWithBattler(NewBattler);
		}
	}
}

void AHUDGameplay::OnHealthUpdated(float CurrentHealth)
{
	UE_LOG(LogTemp, Warning, TEXT("Current Health updated"));
	UnitViewModel->SetCurrentHP(CurrentHealth);
}

void AHUDGameplay::OnMaxHealthUpdated(float MaxHealth)
{
	UE_LOG(LogTemp, Warning, TEXT("Max Health updated"));
	UnitViewModel->SetMaxHP(MaxHealth);
}

void AHUDGameplay::SetBattlerDefinition(ACA_Battler* Battler) const
{
	//UnitViewModel->SetBattlerDefinition(Battler->GetBattlerDefinition());
}