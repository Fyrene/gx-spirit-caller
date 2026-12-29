#include "game/ov002_chain_state.h"
#include "game/ov002_effect.h"
/* Ov002_ResolveFireDarts: dispatch on CE288.f_5a8: 0x7f sums three
 * d0e6c halfwords *100 and forwards to Ov002_DealEffectDamage; 0x80
 * extracts a 5-bit field from self+2 and forwards to
 * Ov002_RequestMultipleDiceRolls, returning 0x7f; anything else returns 0. */
#include "../../../src/overlay002/ov002_core.h"

extern char gOv002_DuelRequestAndReply[];
extern int Ov002_DealEffectDamage(void *self, int arg1, int arg2);
extern void Ov002_RequestMultipleDiceRolls(int arg0, int arg1, int arg2);

int Ov002_ResolveFireDarts(Ov002Effect *self) {
    if (gOv002_Chain.resolveResult == 0x7f) {
        goto is_7f;
    }
    if (gOv002_Chain.resolveResult != 0x80) {
        goto fail;
    }
    {
        unsigned short raw = *(unsigned short *)((char *)self + 2);
        unsigned int field = (unsigned int)(raw << 26) >> 27;
        Ov002_RequestMultipleDiceRolls(self->player, field, 3);
        return 0x7f;
    }
is_7f:
    {
        unsigned short h0 = *(unsigned short *)(gOv002_DuelRequestAndReply + 0xb0);
        unsigned short h1 = *(unsigned short *)(gOv002_DuelRequestAndReply + 0xb2);
        unsigned short h2 = *(unsigned short *)(gOv002_DuelRequestAndReply + 0xb4);
        int sum = h0 + h1 + h2;
        Ov002_DealEffectDamage(self, 1 - self->player, sum * 100);
    }
fail:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveFireDarts)
