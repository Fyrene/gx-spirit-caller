#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetFrame(int x);
extern int Card_GetLevel(int x);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForDeckNormalsUpToLevelThree(int side, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;

    if (i < gOv002_Duel.players[side & 1].deckCount) {
        do {
            int id = gOv002_Duel.players[side & 1].deck[i].id;
            if (Card_IsMonster(id) != 0 && Card_GetFrame(id) == 0 && Card_GetLevel(id) <= 3)
                Ov002_AddToCardList(side, 13, i);
            i++;
        } while (i < gOv002_Duel.players[side & 1].deckCount);
    }
}
