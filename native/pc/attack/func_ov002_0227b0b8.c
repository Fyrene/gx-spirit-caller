#include "stats.h"
#include "game/ov002_duel.h"
extern int Ov002_CanAttack(int player, int i, int one);
extern int Ov002_PassesAttackRestrictions(int player, int i, int one);

int Ov002_AiGetHighestEligibleAttack(int player, int count, int mode) {
    int i;
    int max = -1;
    Ov002CardStats buf;
    for (i = 0; i <= 4; i++) {
        int id;
        int result;

        if (i == count)
            continue;

        id = gOv002_Duel.players[player & 1].slots[i].card.id;
        if (id == 0)
            continue;

        if (mode != 0) {
            result = Ov002_CanAttack(player, i, 1);
        } else {
            result = Ov002_PassesAttackRestrictions(player, i, 1);
        }
        if (result == 0)
            continue;

        Ov002_AiGetMonsterStats(player, i, &buf);
        {
            int v = buf.attack;
            if (v > max)
                max = v;
        }
    }

    return max;
}
