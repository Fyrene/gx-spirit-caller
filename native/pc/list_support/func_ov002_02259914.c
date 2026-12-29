#include "game/ov002_duel.h"

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern int Ov002_CheckPackedEffectActivation(unsigned int a, unsigned int b, int c);

int Ov002_CanActivateGraveEffectById(int player, int code) {
    unsigned int key = ((unsigned)player << 31) & 0x80000000;
    int idx;
    Ov002CardWord *e;
    key |= 0x4e0000;
    key |= (unsigned short)code;
    idx = Ov002_FindLastInGraveById(player, code);
    if (idx < 0) {
        return 0;
    }
    e = &gOv002_Duel.players[player & 1].grave[idx];
    return Ov002_CheckPackedEffectActivation(key, (unsigned short)(e->index * 2 + e->player), 0);
}
