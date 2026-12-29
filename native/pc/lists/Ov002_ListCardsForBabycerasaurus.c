#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetLevel(int id);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForBabycerasaurus(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int side = player & 1;
    unsigned int idx = 0;
    unsigned int count = gOv002_Duel.players[side].deckCount;
    if (count > idx) {
        Ov002CardWord *row = gOv002_Duel.players[side].deck;
        Ov002Player *base = &gOv002_Duel.players[side];
        do {
            int id = row->id;
            if (Card_GetType(id) == 9) {
                if ((int)Card_GetLevel(id) <= 4) {
                    if (Ov002_CanSpecialSummonCard(player, id) != 0) {
                        Ov002_AddToCardList(player, 13, idx);
                    }
                }
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
