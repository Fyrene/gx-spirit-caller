#include "choice.h"
extern int Ov002_PassesAttackRestrictions(int player, int idx, int one);

int Ov002_AiGetHighestCachedAttackExcept(int player, int arg1, int arg2) {
    int idx;
    int max = -1;

    for (idx = 0; idx <= 4; idx++) {
        if (idx == arg1)
            continue;
        if (gOv002_Duel.players[player & 1].slots[idx].card.id == 0)
            continue;
        if (arg2 != 0) {
            if (Ov002_PassesAttackRestrictions(player, idx, 1) == 0)
                continue;
        }
        if (gOv002_AiState_BattleStats.cards[player][idx].attack > max)
            max = gOv002_AiState_BattleStats.cards[player][idx].attack;
    }
    return max;
}
