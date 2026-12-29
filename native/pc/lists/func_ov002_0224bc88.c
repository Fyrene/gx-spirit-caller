#include "game/ov002_duel.h"

extern int Card_GetType(int x);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int a, int b, int c);

void Ov002_ListCardsForOtherPlantGraveRevival(int arg0, int arg1, int unused2) {
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *p;

    if (i < gOv002_Duel.players[arg0 & 1].graveCount) {
        p = gOv002_Duel.players[arg0 & 1].grave;
        do {
            if (Card_GetType(p->id) == 13 && arg1 != p->id) {
                if (Ov002_CanSpecialSummonFromGrave(arg0, arg0, i) != 0) {
                    Ov002_AddToCardList(arg0, 14, i);
                }
            }
            i++;
            p++;
        } while (i < gOv002_Duel.players[arg0 & 1].graveCount);
    }
}
