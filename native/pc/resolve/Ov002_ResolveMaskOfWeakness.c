#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_TryAddSlotEffect(Ov002Effect *arg0, int arg1, int arg2,
                               u16 arg3, unsigned short arg4, unsigned short arg5);

int Ov002_ResolveMaskOfWeakness(Ov002Effect *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) == 0) goto done;
    {
        unsigned int packed = Ov002_GetTargetSlot((void *)self, 0);
        int lo = packed & 0xff;
        int hi = ((unsigned short)packed >> 8) & 0xff;
        u16 val = *(u16 *)((char *)gOv002_Duel_SlotActive + (lo & 1) * 0x868 + hi * 20);
        if (val == 0) goto done;
        Ov002_TryAddSlotEffect(self, lo, hi, self->id, 2, 700);
    }
done:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveMaskOfWeakness)
