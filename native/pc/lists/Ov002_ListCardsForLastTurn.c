#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Ov002_CanSpecialSummonCard(int arg0, int arg1);
extern int Ov002_SlotHasEffectValue(int arg0, int arg1, int arg2, int arg3);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForLastTurn(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;

    int id;
    Ov002CardWord *row;
    if (gOv002_Duel.players[player & 1].deckCount <= i) return;
    row = gOv002_Duel.players[player & 1].deck;
    do {
        id = row->id;
        if (Card_IsMonster(id) != 0 && Ov002_CanSpecialSummonCard(player, id) != 0) {
            if (Ov002_SlotHasEffectValue(player, 11, 0x12a1, row->index * 2 + row->player) == 0) {
                Ov002_AddToCardList(player, 13, i);
            }
        }
        i++;
        row++;
    } while (i < gOv002_Duel.players[player & 1].deckCount);
}
