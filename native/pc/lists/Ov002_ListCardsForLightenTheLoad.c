/* Ov002_ListCardsForLightenTheLoad: if this hand card has level 7 or higher (Ov002_GetHandCardLevel), start action
 * 11 on it. */
#include "game/ov002_duel.h"

extern int Ov002_GetHandCardLevel(int player, int copy);
extern void Ov002_AddToCardList(int player, int kind, int index);

void Ov002_ListCardsForLightenTheLoad(int player, int unused, int index) {
    (void)unused;
    Ov002CardWord *card = &gOv002_Duel.players[player & 1].hand[index];

    if (Ov002_GetHandCardLevel(player, card->index * 2 + card->player) < 7) return;
    Ov002_AddToCardList(player, 11, index);
}
