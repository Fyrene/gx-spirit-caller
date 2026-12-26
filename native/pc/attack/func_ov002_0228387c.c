#include "stats.h"
#include "game/ov002_duel.h"

void func_ov002_0228387c(int player) {
    data_ov002_022cd524 = player;
    for (int side = 0; side < 2; side++)
        for (int slot = 0; slot < 5; slot++)
            if (data_ov002_022cf16c.players[side].slots[slot].card.id)
                func_ov002_0227b090(side, slot, &data_ov002_022cd538.cards[side][slot]);
}
