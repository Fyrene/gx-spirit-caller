#include "game/ov002_chain_state.h"
#include "game/ov002_duel_bytes.h"
#include "game/ov002_effect.h"
#include "../../../src/overlay002/ov002_core.h"

extern char gOv002_DuelRequestAndReply[];

extern void Ov002_RequestRandomHandChoice(int a, int b);
extern void Ov002_QueueShowHandCard(int a, int b);
extern void Ov002_AddPlayerEffect(int bit, int f0, int k, int fld);

struct Slot518 {
    unsigned int id     : 13;
    unsigned int flag13 : 1;
    unsigned int _pad   : 8;
    unsigned int sub    : 8;
    unsigned int _pad2  : 2;
};

int Ov002_ResolveRoyalWritOfTaxation(Ov002Effect *self) {
    int state = gOv002_Chain.resolveResult;

    if (state == 0x7f)
        goto case_7f;

    if (state == 0x80) {
        if (*(int *)((char *)gOv002_HandCounts + ((1 - self->player) & 1) * 0x868) == 0)
            return 0;
        Ov002_RequestRandomHandChoice(1 - self->player, 0);
        return 0x7f;
    }

    goto default_case;

case_7f:
    {
        u16 idx = *(u16 *)((char *)gOv002_DuelRequestAndReply + 0xb0);
        struct Slot518 *slot = (struct Slot518 *)((char *)gOv002_Duel + ((1 - self->player) & 1) * 0x868 + 0x120 + idx * 4);
        int want2 = slot->sub * 2 + slot->flag13;
        int id = slot->id;

        Ov002_QueueShowHandCard(1 - self->player, want2);
        Ov002_AddPlayerEffect(self->player, self->id, 0x11, (u16)id);
        return 0;
    }

default_case:
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveRoyalWritOfTaxation)
