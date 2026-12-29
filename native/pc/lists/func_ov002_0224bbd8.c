#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForSameTypeGraveRevival(int arg0, int arg1, int unused2) {
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *p;
    if (i < gOv002_Duel.players[arg0 & 1].graveCount) {
        p = gOv002_Duel.players[arg0 & 1].grave;
        do {
            if (Card_GetType(p->id) == Card_GetType(arg1)) {
                if (Ov002_CanSpecialSummonFromGrave(arg0, arg0, i) != 0) {
                    Ov002_AddToCardList(arg0, 14, i);
                }
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[arg0 & 1].graveCount);
    }
}
