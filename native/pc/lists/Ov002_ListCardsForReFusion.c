#include "game/ov002_duel.h"

extern int Card_IsFusion(int unused0);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForReFusion(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int i;
    i = 0;
    if (gOv002_Duel.players[player & 1].graveCount <= (unsigned)i) return;
    do {
        if (Card_IsFusion(gOv002_Duel.players[player & 1].grave[i].id) != 0 &&
            Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            Ov002_AddToCardList(player, 14, i);
        }
        i++;
    } while ((unsigned)i < gOv002_Duel.players[player & 1].graveCount);
}
