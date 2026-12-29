/* Ov002_ResolveLevelUpOrDestroyDefender: tag6 + if-else 2 helpers. */
struct F0222edd8Self {
    unsigned short f0;
    struct { unsigned short pad:6; unsigned short tag6:6; unsigned short top:4; } f2;
};
extern int Ov002_ResolveSummonNamedListChoice(struct F0222edd8Self *self, int arg);
extern int Ov002_ResolveDestroyBattleDefender(struct F0222edd8Self *self);
int Ov002_ResolveLevelUpOrDestroyDefender(struct F0222edd8Self *self, int arg) {
    if (self->f2.tag6 == 5) {
        return Ov002_ResolveSummonNamedListChoice(self, arg);
    }
    return Ov002_ResolveDestroyBattleDefender(self);
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveLevelUpOrDestroyDefender)
