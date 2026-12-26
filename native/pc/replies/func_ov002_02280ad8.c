#include "game/ov002_duel.h"
#include "attack/stats.h"

int func_ov002_02280ad8(int player) {
    Ov002Slot *slots = data_ov002_022cf16c.players[player & 1].slots;
    int max = 0;
    for (int i = 0; i < 5; ++i) {
        if (slots[i].card.id) {
            Ov002CardStats stats;
            func_ov002_0227b090(player, i, &stats);
            int value = slots[i].value ? stats.defense : stats.attack;
            if (max <= value)
                max = value;
        }
    }
    return max;
}
