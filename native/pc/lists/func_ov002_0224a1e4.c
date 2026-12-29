#include "game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int area, int index);

void Ov002_ListCardsForEntireDeckAndGrave(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i;

    i = 0;
    if (gOv002_Duel.players[player & 1].deckCount > i) {
        do {
            Ov002_AddToCardList(player, 13, i);
            i++;
        } while (i < gOv002_Duel.players[player & 1].deckCount);
    }
    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        do {
            Ov002_AddToCardList(player, 14, i);
            i++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
