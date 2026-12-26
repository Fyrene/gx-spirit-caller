#include "stats.h"
#include "game/ov002_duel.h"

static inline int max(int a, int b) { return a > b ? a : b; }

void func_ov002_02280a1c(int player, int *out1, int *out2, int flag) {
    Ov002CardStats info;
    int i;

    *out1 = *out2 = 0;
    for (i = 0; i < 5; i++) {
        if (data_ov002_022cf16c.players[player & 1].slots[i].card.id &&
            (data_ov002_022cf16c.players[player & 1].slots[i].active || !flag)) {
            func_ov002_0227b090(player, i, &info);
            *out1 = max(*out1, info.attack);
            *out2 = max(*out2, info.defense);
        }
    }
}
