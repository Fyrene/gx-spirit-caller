/* Ov002_ResolveSummonFromDeckOrTake2000: result = 0221d288(self); if (ce288.f_5a8==0x7e)
 * self->flag_e = 1; if (result==0 && self->flag_e==0)
 * Ov002_DealEffectDamage(self, self->b0, 0x7d0); return result. */

typedef unsigned short u16;

struct Self { u16 f0; u16 b0 : 1; u16 : 15; };

extern char gOv002_Chain[];
extern int Ov002_ResolveSummonFilteredDeckChoice(struct Self *self);
extern int Ov002_DealEffectDamage(struct Self *self, int bit0, int val);

int Ov002_ResolveSummonFromDeckOrTake2000(struct Self *self)
{
    int result;

    result = Ov002_ResolveSummonFilteredDeckChoice(self);
    if (*(int *)(gOv002_Chain + 0x5a8) == 0x7e)
        *(u16 *)((char *)self + 0xe) = 1;
    if (result == 0 && *(u16 *)((char *)self + 0xe) == 0)
        Ov002_DealEffectDamage(self, self->b0, 0x7d0);
    return result;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSummonFromDeckOrTake2000)
