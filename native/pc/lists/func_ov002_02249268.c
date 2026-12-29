#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForRevivalFromEitherGrave(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int j;
    int i;
    int side;
    for (i = 0; i < 2; i++) {
        side = player ^ i;
        for (j = 0; (unsigned)j < gOv002_Duel.players[side & 1].graveCount; j++) {
            if (Card_IsMonster(gOv002_Duel.players[side & 1].grave[j].id)
                && Ov002_CanSpecialSummonFromGrave(player, side, j)) {
                Ov002_AddToCardList(side, 0xe, j);
            }
        }
    }
}
