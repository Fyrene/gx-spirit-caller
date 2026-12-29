#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGraveSpellsForOpponentPick(int a0, int a1, int player)
{
    (void)a0;
    (void)a1;
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (gOv002_Duel.players[player & 1].graveCount <= i) return;
    slot = gOv002_Duel.players[player & 1].grave;
    do {
        if (Card_GetType(slot->id) == 0x16)
            Ov002_AddToCardList(player, 14, i);
        i++;
        slot++;
    } while (i < gOv002_Duel.players[player & 1].graveCount);
}
