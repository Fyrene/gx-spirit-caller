#include "game/ov002_ai.h"
#include "game/ov002_battle.h"
#include "game/ov002_prediction.h"
#include "game/ov002_slot_stats.h"

int Ov002_AiRepliesWithExarionUniverse(void) {
#ifdef GX_DIRECT
    Ov002CardStats record;
    Ov002CardStats *stats = &record;
#else
    int stats[AI_STAT_WORDS];
#endif
    int attack;

    Ov002_AiGetMonsterStats(BATTLE.other, BATTLE.otherSlot, stats);
    attack = Ov002_GetSlotAttack(BATTLE.player, BATTLE.slot);
#ifdef GX_DIRECT
    return (attack - 400) > stats->defense;
#else
    return (attack - 400) > stats[AI_STAT_DEFENCE];
#endif
}
