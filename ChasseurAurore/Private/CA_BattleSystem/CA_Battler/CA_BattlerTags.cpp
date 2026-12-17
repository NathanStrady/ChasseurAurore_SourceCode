
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"

namespace CA_BattlerTags
{
	/** Root */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Battler, "Battler", "Root tag of all the battler tags.");
	
	/** Type */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Battler_Type, "Battler.Type", "Parent tag of the battler types (e.g. Survivor, Monster).");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Battler_Type_Survivor, "Battler.Type.Survivor", "Battler fighting on the player side.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Battler_Type_Monster, "Battler.Type.Monster", "Battler fighting against the player.");
	
	/** Stat */
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Battler_Stat_HP, "Battler.Stat.HP", "Health points of a battler.");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(Battler_Stat_Movement, "Battler.Stat.Movement", "Move points of a battler.");
}