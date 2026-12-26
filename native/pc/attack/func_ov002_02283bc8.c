#include "choice.h"
extern int Ov002_PassesAttackRestrictions(int player, int idx, int one);

int func_ov002_02283bc8(int player, int arg1, int arg2) {
    int idx;
    int max = -1;

    for (idx = 0; idx <= 4; idx++) {
        if (idx == arg1)
            continue;
        if (data_ov002_022cf16c.players[player & 1].slots[idx].card.id == 0)
            continue;
        if (arg2 != 0) {
            if (Ov002_PassesAttackRestrictions(player, idx, 1) == 0)
                continue;
        }
        if (data_ov002_022cd538.cards[player][idx].attack > max)
            max = data_ov002_022cd538.cards[player][idx].attack;
    }
    return max;
}
