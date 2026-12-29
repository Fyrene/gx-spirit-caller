#include "request.h"
#include "game/ov002_duel.h"

extern int Ov002_CanChangeControl(u32 a, u32 b, u32 c);
extern int Ov002_IsUnaffectedBySpell(u32 a, u32 b, u32 c);

int Ov002_FilterControlExchangeMonster(int a, int b, int c) {
    int i = b + c;
    if (a != gOv002_Duel.requestPlayer)
        return 0;
    if (i > 4)
        return 0;
    if (gOv002_Duel.players[a & 1].slots[i].card.id == 0)
        return 0;
    if (Ov002_CanChangeControl(a, i, 0x142a) == 0)
        return 0;
    if (Ov002_IsUnaffectedBySpell(a, i, a != gOv002_Duel.requestValues[1]) != 0)
        return 0;
    return 0x800;
}
