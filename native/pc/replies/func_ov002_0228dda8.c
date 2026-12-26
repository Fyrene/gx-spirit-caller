#include "game/ov002_duel.h"
extern int func_ov002_02267df4(int id);

int func_ov002_0228dda8(int player, int slot) {
    return func_ov002_02267df4(data_ov002_022cf16c.players[player & 1].slots[slot].card.id);
}
