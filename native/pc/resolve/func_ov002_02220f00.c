struct F2 {
    unsigned short bit0 : 1;
    unsigned short pad  : 15;
};

struct F4 {
    unsigned short pad    : 6;
    unsigned short field9 : 9;
    unsigned short top    : 1;
};

struct Self {
    unsigned short f0;
    struct F2 f2;
    struct F4 f4;
};

extern void Ov002_AddPlayerEffect(int bit0, int f0, int c, int field9);

int Ov002_ResolveApplyPlayerEffect(struct Self *self) {
    unsigned int v = 0;
    if (self->f0 == 0x14e2) {
        v = self->f4.field9;
    }
    Ov002_AddPlayerEffect(self->f2.bit0, self->f0, 1, v);
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveApplyPlayerEffect)
