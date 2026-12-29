typedef unsigned short u16;

struct Self02221fc0 {
    char _pad[4];
    u16 f4lo : 2;
    u16 bit2 : 1;
    u16 rest : 13;
};

extern int Ov002_IsTargetStillThere(void *self, int a, int *b);
extern u16 Ov002_GetTargetSlot(void *self, int idx);
extern int Ov002_EffectStillFitsSlot(void *self, int lo, int hi);
extern void Ov002_TrySetFaceDownDefence(void *self, int lo, int hi);

int Ov002_ResolveSetTargetFaceDownDefence(struct Self02221fc0 *self) {
    if (self->bit2 != 0)
        return 0;
    if (Ov002_IsTargetStillThere(self, 0, 0) == 0)
        goto done;
    {
        u16 raw = Ov002_GetTargetSlot(self, 0);
        int lo = raw & 0xff;
        int zx = (unsigned int)(raw << 16) >> 16;
        int hi = (zx >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, lo, hi) == 0)
            goto done;
        Ov002_TrySetFaceDownDefence(self, lo, hi);
    }
done:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSetTargetFaceDownDefence)
