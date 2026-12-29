#include "game/ov002_duel.h"

extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForDeckSummonByExactId(int player, int id, int unused2)
{
    (void)unused2;
    u32 i;

    if (id == 0x15b6)
        id = 0x15b7;
    i = 0;
    if (gOv002_Duel.players[player & 1].deckCount > i) {
        do {
            if (id == gOv002_Duel.players[player & 1].deck[i].id && Ov002_IsSummonTypeAndAttributeAllowed(player, id))
                Ov002_AddToCardList(player, 13, i);
            i++;
        } while (i < gOv002_Duel.players[player & 1].deckCount);
    }
}
