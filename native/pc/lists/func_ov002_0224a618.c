#include "game/ov002_duel.h"

extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForExactIdInHandOrDeck(int player, int unused, int card) {
    (void)unused;
    unsigned idx = 0;
    if (gOv002_Duel.players[player & 1].handCount > idx) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].hand;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (card == row->id) Ov002_AddToCardList(player, 11, idx);
            idx++;
            row++;
        } while (idx < base->handCount);
    }
    idx = 0;
    if (gOv002_Duel.players[player & 1].deckCount > idx) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].deck;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            if (card == row->id) Ov002_AddToCardList(player, 13, idx);
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
