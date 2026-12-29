#include "game/ov002_duel.h"

extern int Card_IsElementalHero(int id);
extern void Ov002_AddToCardList(int a, int b, int c);
void Ov002_ListCardsForDeckElementalHeroes(int a, int unused1, int unused2) {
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
            if (Card_IsElementalHero(p->id) != 0)
                Ov002_AddToCardList(a, 13, i);
            i++;
            p++;
        } while (i < base->deckCount);
    }
}
