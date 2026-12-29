#include "game/ov002_chain_state.h"
#include "../../../src/overlay002/ov002_core.h"

struct Self0221454c {
    u16 f0;
    u16 b0 : 1;
    u16 idx5 : 5;
    u16 _rest2 : 10;
    u16 _fbit01 : 2;
    u16 fbit2 : 1;
    u16 _frest : 13;
};

extern char gOv002_DuelRequestAndReply[];

extern void Ov002_RequestCoinToss(int a, int b, int c, int d);
extern int Ov002_TryDestroyFirstTarget(void *self);

int Ov002_ResolveDestroyOnTwoOfThreeHeads(struct Self0221454c *self) {
    int f5a8;

    if (self->fbit2 != 0) {
        return 0;
    }
    if (Ov002_IsTargetStillThere((void *)self, 0, 0) == 0) {
        goto retzero;
    }

    f5a8 = gOv002_Chain.resolveResult;
    if (f5a8 == 0x7f) {
        goto case7f;
    }
    if (f5a8 != 0x80) {
        goto retzero;
    }

    Ov002_RequestCoinToss(self->b0, self->idx5, 3, 1);
    return 0x7f;

case7f:
    if (*(u16 *)(gOv002_DuelRequestAndReply + 0xb2) >= 2) {
        Ov002_TryDestroyFirstTarget(self);
    }
    return 0;

retzero:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveDestroyOnTwoOfThreeHeads)
