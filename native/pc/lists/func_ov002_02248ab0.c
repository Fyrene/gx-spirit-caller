#include "game/ov002_duel.h"

extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);
void Ov002_ListCardsForDirectFusionSummons(int player, int unused1, int unused2)
{
    (void)unused1;
    (void)unused2;
    u32 side = player & 1;
    u32 i = 0;
    if (gOv002_Duel.players[side].extraCount > i) {
        Ov002CardWord *row;
        row = gOv002_Duel.players[side].extra;
        do {
            int id = row->id;
            if (Card_CanSpecialSummonByEffect(id) && Card_AllowsFusionSummon(id) && Ov002_IsSummonTypeAndAttributeAllowed(player, id))
                Ov002_AddToCardList(player, 12, i);
            i++;
            row++;
        } while (i < gOv002_Duel.players[side].extraCount);
    }
}
