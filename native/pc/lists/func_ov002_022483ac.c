#include "game/ov002_duel.h"

extern u32 Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGraveTraps(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    u32 i = 0;

    if (gOv002_Duel.players[player & 1].graveCount <= i) {
        return;
    }
    do {
        if (Card_GetType(gOv002_Duel.players[player & 1].grave[i].id) == 0x17) {
            Ov002_AddToCardList(player, 14, i);
        }
        i++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
