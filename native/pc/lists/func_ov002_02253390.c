#include <stdlib.h>
/* Ov002_ListCardsForEntireSelectedArea: pick a per-player count table by kind (12-15),
 * then post kind to Ov002_AddToCardList for idx 0..count-1. */
#include "ov002_core.h"

extern int gOv002_Duel_GraveCount[];
extern int gOv002_Duel_RemovedCounts[];

void Ov002_ListCardsForEntireSelectedArea(int player, int unused, int kind) {
    (void)unused;
    int i;
    int count;

    switch (kind) {
    case 14:
        count = *(int *)((char *)gOv002_Duel_GraveCount + (player & 1) * 0x868);
        break;
    case 12:
        count = *(int *)((char *)gOv002_Duel_ExtraCount + (player & 1) * 0x868);
        break;
    case 15:
        count = *(int *)((char *)gOv002_Duel_RemovedCounts + (player & 1) * 0x868);
        break;
    case 13:
        count = *(int *)((char *)gOv002_Duel_DeckCount + (player & 1) * 0x868);
        break;
    default:
        /* EUR 022533a8 jumps to the loop with incoming r7 intact.
         * OpenCardList (through ListCards) and CountListableCards
         * both keep the player in r7 for the ffff selection. */
        if ((unsigned)player > 1 || (unsigned)kind > 31) abort();
        count = player;
        break;
    }

    for (i = 0; i < count; i++) {
        Ov002_AddToCardList(player, kind, i);
    }
}
