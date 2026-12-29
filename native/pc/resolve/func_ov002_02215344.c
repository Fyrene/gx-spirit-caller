/* Ov002_ResolveApplyKindTwoToFittingSlots: nested loop (j:0..1, i:0..4), both calls in the
 * inner body. The "start" and "a" values the disassembly carries in
 * callee-saved regs never change from 0 across the whole function. */
extern int Ov002_EffectStillFitsSlot(void *arg0, int j, int i);
extern int Ov002_TryAddSlotEffect(void *arg0, int j, int i, unsigned short f0,
                               unsigned short two, unsigned short a);

int Ov002_ResolveApplyKindTwoToFittingSlots(void *arg0) {
    int j;
    for (j = 0; j < 2; j++) {
        int i;
        for (i = 0; i < 5; i++) {
            if (Ov002_EffectStillFitsSlot(arg0, j, i) != 0) {
                unsigned short f0 = *(unsigned short *)arg0;
                Ov002_TryAddSlotEffect(arg0, j, i, f0, 2, 0);
            }
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveApplyKindTwoToFittingSlots)
