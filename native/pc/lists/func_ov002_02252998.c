#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern unsigned int Card_GetLevel(int id);
extern int Card_IsInSet1A90(int x);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForCard6808(int player, int unused, int level) {
    (void)unused;
    int b0 = player & 1;
    unsigned int idx = 0;
    unsigned int cnt = gOv002_Duel.players[b0].deckCount;
    if (cnt > idx) {
        Ov002CardWord *row = gOv002_Duel.players[b0].deck;
        Ov002Player *base = &gOv002_Duel.players[b0];
        do {
            int id = row->id;
            if (Card_IsMonster(id) != 0 && (unsigned)level == Card_GetLevel(id) && Card_IsInSet1A90(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
                Ov002_AddToCardList(player, 13, idx);
            }
            idx++;
            row++;
        } while (idx < base->deckCount);
    }
}
