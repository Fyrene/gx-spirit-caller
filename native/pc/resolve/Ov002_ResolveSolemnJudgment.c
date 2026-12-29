#include "../../../src/overlay002/ov002_core.h"

struct Self02216e9cArg {
    char _pad[2];
    u16 b0 : 1;
    u16 idx5 : 5;
    u16 _rest2 : 10;
    u16 _fbit0 : 1;
    u16 bit1 : 1;
    u16 bit2 : 1;
    u16 bit3 : 1;
    u16 _pad45 : 2;
    u16 val9 : 9;
    u16 _pad15 : 1;
};

extern void Ov002_DisableSlotCopyAndShowNegation(int player, int idx, int value);
extern int Ov002_DestroyNegatedSlot(void *, int, int);
extern int Ov002_ResolveNegateAndDestroySummon(void *);

int Ov002_ResolveSolemnJudgment(void *arg0, struct Self02216e9cArg *self) {
    if (self == 0) {
        goto null_case;
    }
    Ov002_DisableSlotCopyAndShowNegation(self->b0, self->idx5, self->val9);

    self->bit1 = 1;
    self->bit2 = self->bit1;
    self->bit3 = self->bit2;

    Ov002_DestroyNegatedSlot(arg0, self->b0, self->idx5);
    goto ret0;
null_case:
    return Ov002_ResolveNegateAndDestroySummon((void *)arg0);
ret0:
    return 0;
}

#include "adapter.h"

GX_RECORDS(Ov002_ResolveSolemnJudgment, 0)
