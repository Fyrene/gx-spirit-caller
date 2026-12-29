#include <stdlib.h>
#include "game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForNamedGraveGroupSummon(int player, int key, int unused2) {
    (void)unused2;
    unsigned int i;
    int match;
    Ov002CardWord *p;
    int kind;
    switch (key) {
    case 0x183d: match = 0x1782; break;
    case 0x1a42: match = 0xfe4; break;
    default: abort(); /* outside the EUR dispatch domain */
    }
    i = 0;
    if (i < gOv002_Duel.players[player & 1].graveCount) {
        kind = 14;
        p = gOv002_Duel.players[player & 1].grave;
        do {
            if (Card_HasSameName(p->id, match) != 0) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, kind, i);
                }
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
