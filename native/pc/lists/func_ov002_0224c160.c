#include "game/ov002_duel.h"

extern unsigned int Card_GetIcon(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForDeckFieldSpells(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (gOv002_Duel.players[player & 1].deckCount <= i) return;
    slot = gOv002_Duel.players[player & 1].deck;
    do {
        if (Card_GetIcon(slot->id) == 2)
            Ov002_AddToCardList(player, 13, i);
        i++;
        slot++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
