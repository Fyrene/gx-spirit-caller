#include "game/ov002_ai.h"
#include "game/ov002_core.h"
#include "game/ov002_prediction.h"

int Ov002_AiFindStrongestMonster(int viewer, int player, int exclude, int useAttack,
        int useDefence) {
    int i;
    int bestScore;
    int bestSlot;
    Ov002Slot *slot;
#ifdef GX_DIRECT
    Ov002CardStats record;
    Ov002CardStats *stats = &record;
#else
    int stats[AI_STAT_WORDS];
#endif

    slot = DUEL.players[player & 1].slots;
    bestSlot = -1;
    bestScore = -1;
    for (i = 0; i < MONSTER_SLOTS; i++, slot++) {
        if (i != exclude && slot->card.id != 0) {
            int score = 0;
            if (viewer == player) {
                Ov002_ComputeFaceUpCardStats(player, i, stats);
            } else {
                Ov002_AiEstimateCardStats(player, i, stats);
            }
            if (useAttack != 0) {
#ifdef GX_DIRECT
                score = stats->attack;
#else
                score = stats[AI_STAT_ATTACK];
#endif
                if (score < 0) {
                    score = 0;
                }
            }
            if (useDefence != 0) {
#ifdef GX_DIRECT
                if (score <= stats->defense) {
                    score = stats->defense;
                }
#else
                if (score <= stats[AI_STAT_DEFENCE]) {
#ifdef GX_DIRECT
                    score = stats->defense;
#else
                    score = stats[AI_STAT_DEFENCE];
#endif
                }
#endif
            }
            if (score > bestScore) {
                bestSlot = i;
                bestScore = score;
            }
        }
    }
    return bestSlot;
}
