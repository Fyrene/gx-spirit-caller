#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForBigWaveSmallWave(int side, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < gOv002_Duel.players[side & 1].handCount)) {
        return;
    }
    k = 11;
    p = gOv002_Duel.players[side & 1].hand;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Ov002_CardHasAttribute(id, 3) != 0 && Ov002_CanSpecialSummonCard(side, id) != 0) {
            Ov002_AddToCardList(side, k, i);
        }
        i++;
        p++;
    } while (i < gOv002_Duel.players[side & 1].handCount);
}
