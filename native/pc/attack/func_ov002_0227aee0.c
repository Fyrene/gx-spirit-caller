#include "stats.h"
#include "game/ov002_duel.h"

void Ov002_ComputeFaceUpCardStats(int player, int slot, Ov002CardStats *out) {
    Ov002Slot *card = &gOv002_Duel.players[player & 1].slots[slot];
    if (card->active) {
        Ov002_ComputeCardStats(player, slot, out);
    } else {
        card->active = 1;
        Ov002_ComputeCardStats(player, slot, out);
        card->active = 0;
    }
}
