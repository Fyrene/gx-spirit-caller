#include "game/ov002_duel_bytes.h"
/* Ov002_ListCardsForTopThreeDeckCards: post kind-13 for indices 0..min(row[0x10],3)-1. */
#include "ov002_core.h"

void Ov002_ListCardsForTopThreeDeckCards(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    int i = 0;
    char *row = (char *)gOv002_Duel + (player & 1) * 0x868;

    while ((unsigned)i < *(u32 *)(row + 0x10) && i < 3) {
        Ov002_AddToCardList(player, 13, i);
        i++;
    }
}
