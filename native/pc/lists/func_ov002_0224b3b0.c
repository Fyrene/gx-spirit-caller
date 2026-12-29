#include "game/ov002_duel.h"

extern int Card_GetFrame(int unused0);
extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonFromGrave(int player, int side, int index);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForNormalGraveRevival(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int b0 = player & 1;
    unsigned int i = 0;

    Ov002CardWord *row;
    if (gOv002_Duel.players[b0].graveCount <= i) return;
    row = gOv002_Duel.players[b0].grave;
    do {
        int id = row->id;
        if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
            Ov002_AddToCardList(player, 14, i);
        }
        i++;
        row++;
    } while (i < gOv002_Duel.players[b0].graveCount);
}
