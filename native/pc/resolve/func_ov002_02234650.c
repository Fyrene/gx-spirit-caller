#include "list_owner.h"
extern int Ov002_CanActivateSpecialSummonWithFreeZone(void *, int);

extern int Ov002_ResolveDestroySelectedSlots(void *x);
extern int Ov002_ResolveReviveSelf(void *self);

int Ov002_ResolveReviveSelfThenDestroyTargets(void *self, int arg1) {
    int f5a8 = gOv002_Chain.result;

    if (f5a8 != 0x7f) {
        if (f5a8 != 0x80)
            goto ret0_only;
        if (Ov002_CanActivateSpecialSummonWithFreeZone(self, arg1) == 0)
            return 0;
        Ov002_ResolveReviveSelf(self);
        return 0x7f;
    }
    Ov002_ResolveDestroySelectedSlots(self);
    return 0;
ret0_only:
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveReviveSelfThenDestroyTargets)
