/* Ov002_ResolveSummonFromListOrDraw: tag6 + if-else 2 helpers. */
struct F0222edb0Self {
    unsigned short f0;
    struct { unsigned short pad:6; unsigned short tag6:6; unsigned short top:4; } f2;
};
extern int Ov002_ResolveSummonNamedListChoice(struct F0222edb0Self *self, int arg);
extern int Ov002_ResolveDrawCards(struct F0222edb0Self *self);
int Ov002_ResolveSummonFromListOrDraw(struct F0222edb0Self *self, int arg) {
    if (self->f2.tag6 == 2) {
        return Ov002_ResolveSummonNamedListChoice(self, arg);
    }
    return Ov002_ResolveDrawCards(self);
}

#include "adapter.h"

GX_CONTEXT_FLAG(Ov002_ResolveSummonFromListOrDraw)
