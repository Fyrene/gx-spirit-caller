#include "stats.h"
#include "game/ov002_duel.h"

void func_ov002_0227aee0(int player, int slot, Ov002CardStats *out) {
    Ov002Slot *card = &data_ov002_022cf16c.players[player & 1].slots[slot];
    if (card->active) {
        Ov002_ComputeCardStats(player, slot, out);
    } else {
        card->active = 1;
        Ov002_ComputeCardStats(player, slot, out);
        card->active = 0;
    }
}
