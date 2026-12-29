/* Ov002_ListCardsForLevelFourHandSummon: if this hand card has level 4 (Ov002_GetHandCardLevel) and Ov002_CanSpecialSummonCard
 * allows it, start action 11 on it. */
#include "game/ov002_duel.h"

extern int Ov002_GetHandCardLevel(int player, int copy);
extern int Ov002_CanSpecialSummonCard(int player, int id);
extern void Ov002_AddToCardList(int player, int kind, int index);

void Ov002_ListCardsForLevelFourHandSummon(int player, int unused, int index) {
    (void)unused;
    Ov002CardWord *card = &gOv002_Duel.players[player & 1].hand[index];
    int id = card->id;

    if (Ov002_GetHandCardLevel(player, card->index * 2 + card->player) != 4) return;
    if (Ov002_CanSpecialSummonCard(player, id) == 0) return;
    Ov002_AddToCardList(player, 11, index);
}
