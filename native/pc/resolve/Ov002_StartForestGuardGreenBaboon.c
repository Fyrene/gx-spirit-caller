#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

typedef unsigned short u16;

extern int Ov002_GetLifePointCost(Ov002Effect *self);
extern int Ov002_StartOptionalActivation(Ov002Effect *self, void *arg1);
extern int check_Ov002_CanActivateSpecialSummonWithFreeZone(void *, void *);
extern void Ov002_QueueLoseLifePointsAsCost(int a, int b);

int Ov002_StartForestGuardGreenBaboon(Ov002Effect *self, void *arg1) {
    u16 s2 = *(u16 *)((char *)self + 2);
    unsigned int xorval = self->player ^ (((unsigned int)s2 << 17) >> 31);

    int called = Ov002_GetLifePointCost(self);

    if (check_Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
        return -1;

    int off = (xorval & 1) * 0x868;
    int count = *(int *)((char *)gOv002_Duel + off);
    if (count <= called)
        return -1;

    int r = Ov002_StartOptionalActivation(self, arg1);
    if (r == 1)
        Ov002_QueueLoseLifePointsAsCost(xorval, called);
    return r;
}

#include "adapter.h"
GX_RECORDS(Ov002_StartForestGuardGreenBaboon, 0)
