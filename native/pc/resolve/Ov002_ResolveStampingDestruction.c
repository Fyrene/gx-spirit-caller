#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_IsTargetStillThere(Ov002Effect *self, int a, int *b);
extern int Ov002_TryDestroySlot(Ov002Effect *self, int a, int b);
extern int Ov002_DealEffectDamage(Ov002Effect *self, int a, int b);

int Ov002_ResolveStampingDestruction(Ov002Effect *self) {
    if (Ov002_IsTargetStillThere(self, 0, 0) != 0) {
        unsigned int packed = Ov002_GetTargetSlot((void *)self, 0);
        int byte0 = packed & 0xff;
        int byte1 = ((unsigned short)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, byte0, byte1) != 0) {
            Ov002_BeginEventGroup();
            if (Ov002_TryDestroySlot(self, byte0, byte1) != 0) {
                Ov002_DealEffectDamage(self, byte0, 0x1f4);
            }
            Ov002_EndEventGroup();
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveStampingDestruction)
