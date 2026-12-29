#include "game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForMagicalScientist(int player, int unused1, int unused2) {
    (void)unused1;
    (void)unused2;
    u32 i;
    int side = player & 1;
    i = 0;
    if (gOv002_Duel.players[side].extraCount <= i) return;
    {
        Ov002CardWord *p;
        p = gOv002_Duel.players[side].extra;
        do {
            int id = p->id;
            if ((int)Card_GetLevel(id) <= 6 && Card_CanSpecialSummonByEffect(id) && Card_AllowsFusionSummon(id) && Ov002_IsSummonTypeAndAttributeAllowed(player, id))
                Ov002_AddToCardList(player, 12, i);
            i++;
            p++;
        } while (i < gOv002_Duel.players[side].extraCount);
    }
}
