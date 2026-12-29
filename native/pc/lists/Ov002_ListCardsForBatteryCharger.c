#include "game/ov002_duel.h"

extern int Card_IsMonster(int x);
extern int Card_IsBatteryman(int x);
extern int Ov002_CanSpecialSummonFromGrave(int player, int other, int idx);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForBatteryCharger(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    int side = player & 1;
    unsigned int i = 0;
    unsigned int count = gOv002_Duel.players[side].graveCount;
    if (i < count) {
        int id;
        Ov002CardWord *row;
        row = gOv002_Duel.players[side].grave;
        do {
            id = row->id;
            if (Card_IsMonster(id) != 0 &&
                Card_IsBatteryman(id) != 0 &&
                Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                Ov002_AddToCardList(player, 14, i);
            }
            i++;
            row++;
        } while (i < gOv002_Duel.players[side].graveCount);
    }
}
