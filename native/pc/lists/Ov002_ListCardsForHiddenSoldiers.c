#include "game/ov002_duel.h"

extern int Ov002_CardHasAttribute(int a, int b);
extern int Ov002_GetHandCardLevel(int side, int index);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForHiddenSoldiers(int player, int unused, int idx) {
    (void)unused;
    int id = gOv002_Duel.players[player & 1].hand[idx].id;
    if (Ov002_CardHasAttribute(id, 2) == 0)
        return;
    if (Ov002_GetHandCardLevel(player, gOv002_Duel.players[player & 1].hand[idx].index * 2 + gOv002_Duel.players[player & 1].hand[idx].player) > 4)
        return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0)
        return;
    Ov002_AddToCardList(player, 0xb, idx);
}
