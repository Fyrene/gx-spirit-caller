#include "stats.h"
#include "game/ov002_duel.h"
extern int func_ov002_021be384(int player, int i, int one);
extern int Ov002_PassesAttackRestrictions(int player, int i, int one);

int func_ov002_0227b0b8(int player, int count, int mode) {
    int i;
    int max = -1;
    Ov002CardStats buf;
    for (i = 0; i <= 4; i++) {
        int id;
        int result;

        if (i == count)
            continue;

        id = data_ov002_022cf16c.players[player & 1].slots[i].card.id;
        if (id == 0)
            continue;

        if (mode != 0) {
            result = func_ov002_021be384(player, i, 1);
        } else {
            result = Ov002_PassesAttackRestrictions(player, i, 1);
        }
        if (result == 0)
            continue;

        func_ov002_0227b090(player, i, &buf);
        {
            int v = buf.attack;
            if (v > max)
                max = v;
        }
    }

    return max;
}
