#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForLevelFourDeckSummon(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    unsigned int count = gOv002_Duel.players[player & 1].deckCount;
    if (i < count) {
        Ov002CardWord *row = gOv002_Duel.players[player & 1].deck;
        Ov002Player *base = &gOv002_Duel.players[player & 1];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0) {
                if (Card_GetLevel(id) == 4) {
                    if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                        Ov002_AddToCardList(player, 13, i);
                    }
                }
            }
            i++;
            row++;
        } while (i < base->deckCount);
    }
}
