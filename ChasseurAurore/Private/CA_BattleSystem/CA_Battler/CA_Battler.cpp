// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Battler/CA_Battler.h"

#include "CA_BattleSystem/CA_AbilitySystemComponent/CA_BaseAbilitySystemComponent.h"
#include "CA_BattleSystem/CA_Attributes/CA_BaseGameAttributeSet.h"
#include "CA_Phys\CA_CollisionDefinition.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerDefinition.h"
#include "Engine.h"
#include "Ability/BaseAbilitySet.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_Battler/CA_OutlineComponent.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_WorldHealthBar.h"
#include "Component/ActorGridMovementComponent.h"
#include "Components/WidgetComponent.h"


// Sets default values
ACA_Battler::ACA_Battler()
{
	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	Battler_CapsuleComponent = CreateDefaultSubobject<UCapsuleComponent>(TEXT("Battler_CapsuleComponent"));
	Battler_CapsuleComponent->InitCapsuleSize(50.0f, 96.0f);
	Battler_CapsuleComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	Battler_CapsuleComponent->SetCollisionObjectType(ECC_BATTLER);
	Battler_CapsuleComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	Battler_CapsuleComponent->SetCollisionResponseToChannel(ECC_BATTLER, ECR_Block);
	SetRootComponent(Battler_CapsuleComponent);

	Battler_SkeletalMeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Battler_SkeletalMeshComponent"));
	Battler_SkeletalMeshComponent->SetupAttachment(Battler_CapsuleComponent);
	Battler_SkeletalMeshComponent->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));
	Battler_SkeletalMeshComponent->SetRelativeLocation(FVector(0.f, 0.f, -96.f));
	Battler_SkeletalMeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	
	Battler_OutlineComponent = CreateDefaultSubobject<UCA_OutlineComponent>(TEXT("Battler_OutlineComponent"));
	Battler_AbilitySystemComponent = CreateDefaultSubobject<UCA_AbilitySystemComponent>(TEXT("Battler_AbilitySystemComponent"));
	Battler_ActorGridMovementComponent = CreateDefaultSubobject<UActorGridMovementComponent>(TEXT("Battler_ActorGridMovementComponent"));
	
	Battler_HealthBarWidgetComponent = CreateDefaultSubobject<UWidgetComponent>(TEXT("HealthBarWidget"));
	Battler_HealthBarWidgetComponent->SetupAttachment(GetRootComponent());
	Battler_HealthBarWidgetComponent->SetRelativeLocation(FVector(0.f, 0.f, 120.f));
	Battler_HealthBarWidgetComponent->SetWidgetSpace(EWidgetSpace::World);
	Battler_HealthBarWidgetComponent->SetDrawAtDesiredSize(true);
	Battler_HealthBarWidgetComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ACA_Battler::OnGridHoverChanged_Implementation(const bool bHovered)
{
	if (Battler_OutlineComponent)
	{
		Battler_OutlineComponent->SetHovered(bHovered);
	}
}

void ACA_Battler::OnGridSelectionChanged_Implementation(const bool bSelected)
{
	if (Battler_OutlineComponent)
	{
		Battler_OutlineComponent->SetSelected(bSelected);
	}
}

// Called when the game starts or when spawned
void ACA_Battler::BeginPlay()
{
	Super::BeginPlay();
	
	if (Battler_AbilitySystemComponent)
	{
		//BattlerDefinition->BattlerStats.GetRow<FBattlerStatDefinition>(FString("Battler Init"));
		
		TestGameAttributeSet = Battler_AbilitySystemComponent->GetSet<UCA_BaseGameAttributeSet>();
		TestGameAttributeSet->SetHealth(Health);
		TestGameAttributeSet->SetMaxHealth(MaxHealth);
		
		if (Battler_AbilitySet)
		{
			Battler_AbilitySet->GiveToAbilitySystem(Battler_AbilitySystemComponent);
		}
	}
	
	if (Battler_WorldHealthBar)
	{
		Battler_HealthBarWidgetComponent->SetWidgetClass(Battler_WorldHealthBar);
	}
	Battler_HealthBarWidgetComponent->InitWidget();
	
	if (UCA_WorldHealthBar* Bar = Cast<UCA_WorldHealthBar>(Battler_HealthBarWidgetComponent->GetUserWidgetObject()))
	{
		Bar->SetMaxHealth(GetMaxHP());
		Bar->SetCurrentHealth(GetCurrentHP());
		GetCurrentHPUpdated().AddDynamic(Bar, &UCA_WorldHealthBar::SetCurrentHealth);
		GetMaxHPUpdated().AddDynamic(Bar, &UCA_WorldHealthBar::SetMaxHealth);
	}
}

void ACA_Battler::SetHovered(bool bInHovered)
{
	if (Battler_OutlineComponent)
	{
		Battler_OutlineComponent->SetHovered(bInHovered);
	}
}

void ACA_Battler::SetFacingRight(bool bRight)
{
	FixedRotation = FRotator(0.f, bRight ? -90.f : 90.f, 0.f);
	SetActorRotation(FixedRotation);
}

void ACA_Battler::SetSelected(bool bInSelected)
{
	if (Battler_OutlineComponent)
	{
		Battler_OutlineComponent->SetSelected(bInSelected);
	}
}

float ACA_Battler::GetGroundOffset() const
{
	if (const UCapsuleComponent* Capsule = FindComponentByClass<UCapsuleComponent>())
	{
		const float CapsuleBottomZ = Capsule->GetComponentLocation().Z - Capsule->GetScaledCapsuleHalfHeight();
		return GetActorLocation().Z - CapsuleBottomZ;
	}

	return 0.f;
}

void ACA_Battler::UpdateHealth()
{
	TestGameAttributeSet->SetHealth(GetCurrentHP());
	TestGameAttributeSet->SetMaxHealth(GetMaxHP());
	OnCurrentHPUpdated.Broadcast(GetCurrentHP());
	OnMaxHPUpdated.Broadcast(GetMaxHP());
	
	const UCA_BattleManager* Manager = GetWorld()->GetSubsystem<UCA_BattleManager>();
	if (GetCurrentHP() <= 0.f)
	{
		Manager->GetCurrentBattle()->RemoveBattlerFromCombat(this);
	}
}

void ACA_Battler::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	
	if (BattlerDefinition)
	{
		BattlerType = BattlerDefinition->BattlerType;
		if (Battler_SkeletalMeshComponent)
		{
			//Battler_SkeletalMeshComponent->SetSkeletalMesh(BattlerDefinition->BattlerMesh);
			//Battler_SkeletalMeshComponent->SetAnimInstanceClass(BattlerDefinition->BattlerAnimationInstanceClass);
		}
	}
}

// Called every frame
void ACA_Battler::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	if (TestGameAttributeSet)
	{
		if(GEngine)
			GEngine->AddOnScreenDebugMessage(1, 15.0f, FColor::Yellow, FString::Printf(TEXT("CURRENT HEALTH : %f"), TestGameAttributeSet->GetHealth()));
			GEngine->AddOnScreenDebugMessage(2, 15.0F, FColor::Green, FString::Printf(TEXT("Max Health : %f"), TestGameAttributeSet->GetMaxHealth()));
			GEngine->AddOnScreenDebugMessage(3, 15.0f, FColor::Blue, FString::Printf(TEXT("ID : %f"), TestGameAttributeSet->GetID()));
	}
}


