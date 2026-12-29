#include "game/ov002_duel.h"

extern int Card_IsInSet1837_1913_1962_19BF(int id);
extern int Ov002_CanSpecialSummonCard(int player, int id);
extern void Ov002_AddToCardList(int player, int kind, int index);

void Ov002_ListCardsForCard6514(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    u32 i = 0;
    if (gOv002_Duel.players[player & 1].deckCount <= i)
        return;
    do {
        int id = gOv002_Duel.players[player & 1].deck[i].id;
        if (Card_IsInSet1837_1913_1962_19BF(id) && Ov002_CanSpecialSummonCard(player, id))
            Ov002_AddToCardList(player, 13, i);
        i++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
