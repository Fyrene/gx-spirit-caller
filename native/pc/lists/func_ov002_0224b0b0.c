#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetLevel(int id);
extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int a, int b);

void Ov002_ListCardsForDeckWarriorsUpToLevelFour(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    unsigned int i;

    i = 0;
    if (gOv002_Duel.players[player & 1].deckCount > i) {
        do {
            int id = gOv002_Duel.players[player & 1].deck[i].id;
            if (Card_IsMonster(id) && Card_GetLevel(id) <= 4 && Card_GetType(id) == 0xf)
                Ov002_AddToCardList(player, 0xd, i);
            i++;
        } while (i < gOv002_Duel.players[player & 1].deckCount);
    }
}
