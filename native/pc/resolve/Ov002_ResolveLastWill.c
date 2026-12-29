#include "game/ov002_chain_state.h"
#include "../../../src/overlay002/ov002_core.h"

struct Self {
    u16 f0;
    u16 b0     : 1;
    u16 _pad1  : 5;
    u16 kind   : 6;
    u16 f12_13 : 2;
    u16 _pad2  : 2;
};

extern void Ov002_AddPlayerEffect(int, int, int, int);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_QueueRemoveSlotEffect(int, int, int, int);
extern int Ov002_ResolveSummonFilteredDeckChoice(void *);

int Ov002_ResolveLastWill(struct Self *self) {
    if (self->f12_13 != 2 || self->kind == 0x23) {
        Ov002_AddPlayerEffect(self->b0, self->f0, 1, 0);
        Ov002_ShowPrompt(self->b0, 0xa2);
        return 0;
    }

    if (gOv002_Chain.resolveResult == 0x80) {
        Ov002_QueueRemoveSlotEffect(self->b0, 0xb, self->f0, 0);
    }
    return Ov002_ResolveSummonFilteredDeckChoice(self);
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveLastWill)
