#include "game/ov002_duel.h"

extern int Card_IsDarkScorpion(int id);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForDarkScorpionMeanaeTheThorn(int player, int arg1, int mode) {
    (void)arg1;
    if (mode == 1) {
        unsigned int idx = 0;
        if (gOv002_Duel.players[player & 1].deckCount > idx) {
            Ov002CardWord *row = gOv002_Duel.players[player & 1].deck;
            Ov002Player *base = &gOv002_Duel.players[player & 1];
            do {
                if (Card_IsDarkScorpion(row->id))
                    Ov002_AddToCardList(player, 13, idx);
                idx++;
                row++;
            } while (idx < base->deckCount);
        }
    } else {
        Ov002CardWord *row;
        char *base;
        unsigned int idx = 0;
        if (gOv002_Duel.players[player & 1].graveCount > idx) {
            row = gOv002_Duel.players[player & 1].grave;
            base = (char *)&gOv002_Duel.players[player & 1];
            do {
                if (Card_IsDarkScorpion(row->id))
                    Ov002_AddToCardList(player, 14, idx);
                idx++;
                row++;
            } while (idx < *(unsigned int *)(base + 0x14));
        }
    }
}
