#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForSameTypeGraveCards(int player, int card, int unused2) {
    (void)unused2;
    unsigned idx = 0;
    if (gOv002_Duel.players[player & 1].graveCount > idx) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].grave;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (Card_GetType(row->id) == Card_GetType(card)) Ov002_AddToCardList(player, 14, idx);
            idx++;
            row++;
        } while (idx < base->graveCount);
    }
}
