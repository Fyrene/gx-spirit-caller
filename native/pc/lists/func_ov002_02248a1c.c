#include "game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForGravePolymerization(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    u32 side = player & 1;
    u32 i = 0;
    if (gOv002_Duel.players[side].graveCount > i) {
        Ov002CardWord *row;
        row = gOv002_Duel.players[side].grave;
        do {
            if (Card_HasSameName(row->id, 0x12e5))
                Ov002_AddToCardList(player, 14, i);
            i++;
            row++;
        } while (i < gOv002_Duel.players[side].graveCount);
    }
}
