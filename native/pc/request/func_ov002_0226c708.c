#include "request.h"
extern int Card_IsMonster(u32 a);
extern int Card_IsToken(u32 a);
extern int Card_CanSpecialSummonByEffect(u32 a);

int Ov002_FilterInfernoRecklessSummonMonster(int a, int b, int c) {
    int idx = b + c;
    if (a != gOv002_Duel.requestPlayer || idx > 4)
        return 0;
    const Ov002Slot *slot = &gOv002_Duel.players[a & 1].slots[idx];
    u32 id = slot->card.id;
    if (!id || !slot->active)
        return 0;
    if (Card_IsMonster(id) == 0)
        return 0;
    if (Card_IsToken(id) != 0)
        return 0;
    return (Card_CanSpecialSummonByEffect(id) != 0) ? 0x800 : 0;
}
