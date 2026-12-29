#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetFrame(int unused0);
extern int Card_IsElementalHero(int id);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForHEROFlash(int a, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int player = a & 1;
    u32 i = 0;
    Ov002CardWord *p;
    Ov002Player *base;
    if (i < gOv002_Duel.players[player].deckCount) {
        base = &gOv002_Duel.players[(u32)player];
        p = base->deck;
        do {
            u32 id = p->id;
            if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Card_IsElementalHero(id) != 0 && Ov002_CanSpecialSummonCard(a, id) != 0)
                Ov002_AddToCardList(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
