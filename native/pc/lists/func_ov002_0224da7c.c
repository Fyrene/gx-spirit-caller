#include "game/ov002_duel.h"

extern int Card_HasSameName(int a, int b);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForPotOfGreedHandCost(int player, int arg1, int idx) {
    (void)arg1;
    if (Card_HasSameName(gOv002_Duel.players[player & 1].hand[idx].id, 0x12ec) == 0) return;
    if (Ov002_GoesToGrave(gOv002_Duel.players[player & 1].hand[idx].index * 2 + gOv002_Duel.players[player & 1].hand[idx].player) == 0) return;
    Ov002_AddToCardList(player, 0xb, idx);
}
