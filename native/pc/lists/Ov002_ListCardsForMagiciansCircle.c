#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetAttackOrUnknown(int unused0);
extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForMagiciansCircle(int side, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *p;
    int k;
    unsigned int id;
    if (!(i < gOv002_Duel.players[side & 1].deckCount)) {
        return;
    }
    k = 13;
    p = gOv002_Duel.players[side & 1].deck;
    do {
        id = p->id;
        if (Card_IsMonster(id) != 0 && Card_GetAttackOrUnknown(id) <= 2000 && Card_GetType(id) == 18) {
            if (Ov002_CanSpecialSummonCard(side, id) != 0) {
                Ov002_AddToCardList(side, k, i);
            }
        }
        i++;
        p++;
    } while (i < gOv002_Duel.players[side & 1].deckCount);
}
