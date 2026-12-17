#include "../Public/CA_BattleSystem/CA_Abilities/CA_AbilitiesTags.h"


namespace CA_AbilityTags
{
#pragma region Ability Type
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type, 
		"Ability.Type", "Parent tag of all ability types. Used to apply buffs or debuffs depending on an ability's type.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Melee, 
		"Ability.Type.Melee", "Define the Melee ability type, all the skills that activate in melee range.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Ranged, 
		"Ability.Type.Ranged", "Define the Ranged ability type, all the skills that activate at a distance.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Protection, 
		"Ability.Type.Protection", "Define the Protection ability type, all the skills that protect another battler/or multiple battlers.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Light, 
		"Ability.Type.Light", "Define the Light ability type, all the skills that capture tiles with light.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Movement, 
		"Ability.Type.Movement", "Define the Movement ability type, all the skills that involve movement.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Ability_Type_Knockback, 
		"Ability.Type.Knockback", "Define the Knockback ability type, all the skills that force a battler/battlers to move.");
#pragma endregion
}
	
