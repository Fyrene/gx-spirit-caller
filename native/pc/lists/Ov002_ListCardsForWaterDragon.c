#include "game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForWaterDragon(int player, int unused, int code) {
    (void)unused;
    unsigned int i = 0;
    Ov002CardWord *e;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        e = gOv002_Duel.players[player & 1].grave;
        do {
            if (Card_HasSameName(e->id, code) != 0 && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0)
                Ov002_AddToCardList(player, 14, i);
            i++;
            e++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
