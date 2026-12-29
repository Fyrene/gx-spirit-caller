extern int Ov002_IsTargetStillThere(void *self, int i, int *out);
extern int Ov002_EffectStillFitsSlot(void *self, int a, int b);
extern int Ov002_ReturnSlotToHand(void *self, int a, int b);

int Ov002_ResolveReturnTargetToHand(void *self, int unused1) {
    (void)unused1;
    int v;
    int a;
    int b;
    if (Ov002_IsTargetStillThere(self, 0, &v)) {
        a = v & 0xff;
        b = ((unsigned short)v >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, a, b)) {
            Ov002_ReturnSlotToHand(self, a, b);
        }
    }
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveReturnTargetToHand)
