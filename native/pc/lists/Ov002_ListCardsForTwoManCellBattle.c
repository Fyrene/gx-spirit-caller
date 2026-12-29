#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_GetFrame(int unused0);
extern int Ov002_GetHandCardLevel(int a, int b);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForTwoManCellBattle(int player, int unused, int idx) {
    (void)unused;
    int id = gOv002_Duel.players[player & 1].hand[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetFrame(id) != 0) return;
    if (Ov002_GetHandCardLevel(player, gOv002_Duel.players[player & 1].hand[idx].index * 2 + gOv002_Duel.players[player & 1].hand[idx].player) != 4) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, 11, idx);
}
