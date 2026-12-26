#include "../../../src/overlay002/ov002_core.h"

extern int func_ov002_022018cc(void *arg1, int a, int idx);

int func_ov002_0228ae18(struct Ov002Self *self, void *arg1) {
    if (arg1 == 0)
        return 0;
    if (self->b0 != (Ov002_GetTargetSlot(arg1, 0) & 0xff))
        return 0;
    int i;
    for (i = 0; i <= 10; i++) {
        if (func_ov002_022018cc(arg1, 1 - self->b0, i) != 0)
            return 1;
    }
    return 0;
}

#include "tests.h"

int test_func_ov002_0228ae18(PcAiCard *card, PcAiCard *other)
{
    return func_ov002_0228ae18((void *)card, other);
}
