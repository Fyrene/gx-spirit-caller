#include "game/ov002_duel.h"

extern unsigned int Card_GetLevel(int id);
extern int Card_CanSpecialSummonByEffect(int id);
extern int Card_AllowsFusionSummon(int a0);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int arg0, int arg1);
extern void Ov002_AddToCardList(int player, int kind, int idx);

void Ov002_ListCardsForMetamorphosis(int player, int unused, int typeArg)
{
    (void)unused;
    unsigned int type = typeArg;
    unsigned int i = 0;
    Ov002CardWord *slot;
    if (gOv002_Duel.players[player & 1].extraCount <= i) return;
    slot = gOv002_Duel.players[player & 1].extra;
    do {
        int id = slot->id;
        if (type == Card_GetLevel(id) && Card_CanSpecialSummonByEffect(id) != 0 && Card_AllowsFusionSummon(id) != 0 && Ov002_IsSummonTypeAndAttributeAllowed(player, id) != 0)
            Ov002_AddToCardList(player, 12, i);
        i++;
        slot++;
    } while (i < gOv002_Duel.players[player & 1].extraCount);
}
