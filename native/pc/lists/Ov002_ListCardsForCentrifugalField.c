#include "game/ov002_duel.h"

extern int Ov002_GetFusionMaterialCount(int key);
extern int Ov002_GetFusionMaterialRequirement(int key, int idx);
extern int Card_HasSameName(int a, int b);
extern int Ov002_CanSpecialSummonFromGrave(int a, int b, int c);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForCentrifugalField(int player, int unused, int key) {
    (void)unused;
    int i;
    int j;
    int count;
    int id;
    Ov002CardWord *row;
    unsigned int side;
    count = Ov002_GetFusionMaterialCount(key);
    side = player & 1;
    i = 0;
    if (gOv002_Duel.players[side].graveCount > (unsigned)i) {
    row = gOv002_Duel.players[side].grave;
    do {
        id = row->id;
        for (j = 0; j < count; j++) {
            if (Card_HasSameName(Ov002_GetFusionMaterialRequirement(key, j), id) != 0) {
                if (Ov002_CanSpecialSummonFromGrave(player, player, i) != 0) {
                    Ov002_AddToCardList(player, 14, i);
                    break;
                }
            }
        }
        i++;
        row++;
    } while ((unsigned)i < gOv002_Duel.players[side].graveCount);
}
}
