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
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_QueueRemoveSlotEffect(int, int, int, int);
extern int func_ov002_0221d288(void *);

int Ov002_ResolveLastWill(struct Self *self) {
    if (self->f12_13 != 2 || self->kind == 0x23) {
        Ov002_AddPlayerEffect(self->b0, self->f0, 1, 0);
        func_ov002_021ae400(self->b0, 0xa2);
        return 0;
    }

    if (CE288->f_5a8 == 0x80) {
        Ov002_QueueRemoveSlotEffect(self->b0, 0xb, self->f0, 0);
    }
    return func_ov002_0221d288(self);
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveLastWill)
