#include "game/ov002_duel.h"

extern unsigned int Card_GetType(int id);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForGraveBeastRevival(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    unsigned int i = 0;
    Ov002CardWord *row;
    if (gOv002_Duel.players[player & 1].graveCount > i) {
        row = gOv002_Duel.players[player & 1].grave;
        do {
            if (Card_GetType(row->id) == 0xb) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, 14, i);
                }
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[player & 1].graveCount);
    }
}
