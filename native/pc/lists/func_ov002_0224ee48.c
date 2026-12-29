#include "game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGraveToDeckTop(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int idx = 0;
    int side = player & 1;
    if (gOv002_Duel.players[side].graveCount > idx) {
        do {
            Ov002_AddToCardList(player, 14, idx);
            idx++;
        } while (idx < gOv002_Duel.players[side].graveCount);
    }
}
