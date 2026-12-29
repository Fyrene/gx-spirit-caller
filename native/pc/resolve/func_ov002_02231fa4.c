typedef unsigned short u16;
struct S { u16 f0; u16 bit0:1; u16 rest:15; };
struct G { char pad[0x5a8]; int mode; };
extern struct G gOv002_Chain;
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_DealEffectDamage(struct S *self, int a, int b);
extern int Ov002_ResolveDestroyFittingSlots(struct S *self);
int Ov002_ResolveDeal1000PerSlotThenDestroy(struct S *self) {
    switch (gOv002_Chain.mode) {
    case 0x80:
        Ov002_DealEffectDamage(self, 1 - self->bit0, Ov002_CountFittingSlots(self) * 1000);
        return 0x7f;
    case 0x7f:
        return Ov002_ResolveDestroyFittingSlots(self);
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDeal1000PerSlotThenDestroy)
