#include "../../../src/overlay002/ov002_core.h"

struct Self02240a10 {
    u16 f0;
    u16 b0 : 1;
    u16 _pad1 : 15;
    u16 _f4;
    u16 f6;
};


int Ov002_FitsTwoOwnThenOpponent(void *record, int arg1, int arg2) {
    struct Self02240a10 *self = record;
    int hb;

    if (Ov002_EffectFitsSlot(self, arg1, arg2) == 0) {
        return 0;
    }

    hb = ((unsigned int)self->f6 << 16) >> 24;

    switch (hb) {
    case 2:
        return self->b0 != arg1;
    case 1:
        {
            u16 packed = (u8)arg1 | ((u16)(u8)arg2 << 8);
            if (Ov002_GetTargetSlot((void *)self, 0) == packed) {
                return 0;
            }
        }
        /* fallthrough */
    case 0:
        if (arg1 == self->b0) {
            return 1;
        }
        break;
    }
    return 0;
}
