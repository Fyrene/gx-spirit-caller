#include <stdlib.h>
#include "game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForNamedDeckSummon(int player, int arg1, int unused2) {
    (void)unused2;
    unsigned i;
    int target;
    Ov002CardWord *p;
    switch (arg1) {
    case 0x1232: target = 0x1117; break;
    case 0x12de: target = 0xfc9; break;
    default: abort(); /* outside the EUR dispatch domain */
    }
    i = 0;
    if (gOv002_Duel.players[player & 1].deckCount <= i) return;
    p = gOv002_Duel.players[player & 1].deck;
    do {
        int id = p->id;
        if (Card_HasSameName(id, target) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0)
            Ov002_AddToCardList(player, 13, i);
        i++;
        p++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
