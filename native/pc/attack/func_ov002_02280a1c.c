#include "stats.h"
#include "game/ov002_duel.h"

static inline int max(int a, int b) { return a > b ? a : b; }

void Ov002_AiGetHighestAttackAndDefense(int player, int *out1, int *out2, int flag) {
    Ov002CardStats info;
    int i;

    *out1 = *out2 = 0;
    for (i = 0; i < 5; i++) {
        if (gOv002_Duel.players[player & 1].slots[i].card.id &&
            (gOv002_Duel.players[player & 1].slots[i].active || !flag)) {
            Ov002_AiGetMonsterStats(player, i, &info);
            *out1 = max(*out1, info.attack);
            *out2 = max(*out2, info.defense);
        }
    }
}
