// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace CA_GameCueTags
{
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Puce_BaseAttack_Slash);

	// Baggagiste
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Baggagiste_BaseAttack_CaseInTheHead);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Baggagiste_SkillAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Baggagiste_SkillAttack_BearPush);

	// Mecano
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Mecano_BaseAttack_Shoot);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Mecano_BaseAttack_SteamNailGun);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Mecano_SkillAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Mecano_SkillAttack_LightRay);

	// Dancer
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Dancer_BaseAttack_Pirouette);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Dancer_SkillAttack);
	UE_DECLARE_GAMEPLAY_TAG_EXTERN(GameCue_Dancer_SkillAttack_HighKick);
}
