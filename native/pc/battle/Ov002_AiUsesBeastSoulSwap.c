#include "ai.h"
extern int Ov002_CanSpecialSummon(int a);
extern int Card_IsSpecialSummonOnly(int id);

int Ov002_AiUsesBeastSoulSwap(PcAiCard *obj, PcAiCard *other) {
    (void)other;
    int i;

    if (Ov002_CanSpecialSummon(obj->side) == 0) {
        return 0;
    }
    for (i = 0; i <= 4; i++) {
        if (Ov002_EffectFitsSlot(obj, obj->side, i) != 0) {
            if (((gOv002_Duel.players[obj->side & 1].slots[i].flags >> 22) & 1) + ((gOv002_Duel.players[obj->side & 1].slots[i].flags >> 23) & 1) != 0) {
                if (Card_IsSpecialSummonOnly(gOv002_Duel.players[obj->side & 1].slots[i].card.id) == 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
