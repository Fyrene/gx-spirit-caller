#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern int Ov002_IsCardVisible(int player, int kind, int extra);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForVisibleRemovedSameType(int player, int card, int unused2) {
    (void)unused2;
    unsigned i = 0;
    if (i < gOv002_Duel.players[player & 1].removedCount) {
        do {
            int id = gOv002_Duel.players[player & 1].removed[i].id;
            if (Card_IsMonster(id) != 0 &&
                Card_GetType(id) == Card_GetType(card) &&
                Ov002_IsCardVisible(player, 15, i) != 0)
                Ov002_AddToCardList(player, 15, i);
            i++;
        } while (i < gOv002_Duel.players[player & 1].removedCount);
    }
}
