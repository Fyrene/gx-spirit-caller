#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_FindInExtraDeckById(int player, int arg1);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern void Ov002_StartSpecialSummonAskPosition(int side, void *p, int c, int d);

int Ov002_ResolveSummonStoredFusion(Ov002Effect *self) {
    int r4;

    r4 = Ov002_FindInExtraDeckById(self->player, *(unsigned short *)((char *)self + 8));
    if (Ov002_CanSpecialSummon(self->player) == 0)
        return 0;
    if (Ov002_CountFreeMonsterZones(self->player) == 0)
        return 0;
    if (r4 >= 0) {
        Ov002_StartSpecialSummonAskPosition(self->player,
            (char *)gOv002_Duel + (self->player & 1) * 0x868 + 0x3a0 + r4 * 4,
            1, 0);
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSummonStoredFusion)
