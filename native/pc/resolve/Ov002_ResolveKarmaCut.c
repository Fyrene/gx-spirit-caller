#include "game/ov002_chain_state.h"
#include "game/ov002_duel_bytes.h"
/* Ov002_ResolveKarmaCut: gOv002_Chain.resolveResult state-machine ticker (sibling of the
 * other ov002 tickers). Dispatches on state-125 via a dense jump table
 * (0..3 -> 125..128), no default catch beyond the table's own range
 * check. */
#include "../../../src/overlay002/ov002_core.h"

typedef unsigned short u16;

struct S022360ac {
    u16 f0;
    u16 b0 : 1;
    u16 _pad0 : 15;
    char _pad1[8];
    u16 fc;
};

extern int Ov002_FindLastInGraveById(int player, int arg1);
extern int Ov002_CanRemoveFromGrave(int arg0, int arg1);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern int Ov002_RemoveSlotFromPlay(void *a, int b, int c, int d);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);

int Ov002_ResolveKarmaCut(struct S022360ac *self)
{
    int state = gOv002_Chain.resolveResult;

    switch (state) {
    case 128: {
        int val, lo, hi;

        if (Ov002_IsTargetStillThere((void *)self, 0, 0) == 0) {
            goto fail128;
        }

        val = Ov002_GetTargetSlot((void *)self, 0);
        lo = val & 0xff;
        hi = (((u16)val) >> 8) & 0xff;

        if (Ov002_EffectStillFitsSlot(self, lo, hi) == 0) {
            goto fail128;
        }
        if (Ov002_RemoveSlotFromPlay(self, lo, hi, 0) == 0) {
            goto fail128;
        }

        {
            Ov002CardWord *slot = (Ov002CardWord *)
                (gOv002_Duel + (lo & 1) * 0x868 + hi * 20 + 0x30);
            self->fc = slot->id;
        }
        return 0x7f;
fail128:
        return 0;
    }
    case 127: {
        int bit0 = self->b0;
        int opp = 1 - bit0;

        if (Ov002_CanRemoveFromGrave(bit0, opp) == 0) {
            return 0;
        }
        Ov002_BeginEventGroup();
        return 0x7e;
    }
    case 126: {
        int opp = 1 - self->b0;
        int idx = Ov002_FindLastInGraveById(opp, self->fc);

        if (idx < 0) {
            return 0x7d;
        }
        {
            int opp2 = 1 - self->b0;
            Ov002CardWord *rec = (Ov002CardWord *)
                (gOv002_Duel + (opp2 & 1) * 0x868 + 0x418 + idx * 4);
            Ov002_QueueRemoveFromPlayByGraveCopy(opp2, rec, 1);
        }
        return 0x7e;
    }
    case 125:
        Ov002_EndEventGroup();
        return 0;
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveKarmaCut)
