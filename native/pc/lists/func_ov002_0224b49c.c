#include <stdlib.h>
#include "game/ov002_duel.h"

extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForPairedExtraDeckSummon(int player, int id, int unused2) {
    (void)unused2;
    int other;
    unsigned int idx;
    Ov002Player *base;
    Ov002CardWord *row;
    switch (id) {
    case 0x1507: other = 0x1508; break;
    case 0x1508: other = 0x1507; break;
    default: abort(); /* outside the EUR dispatch domain */
    }
    idx = 0;
    if (gOv002_Duel.players[player & 1].extraCount > idx) {
        row = gOv002_Duel.players[player & 1].extra;
        base = &gOv002_Duel.players[player & 1];
        do {
            if (row->id == other) {
                if (Ov002_IsSummonTypeAndAttributeAllowed(player, other) != 0) {
                    Ov002_AddToCardList(player, 12, idx);
                }
            }
            idx++;
            row++;
        } while (idx < base->extraCount);
    }
}
