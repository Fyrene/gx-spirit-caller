/* Ov002_ResolveSpatialCollapse: switch on data_ov002_022ce288.result (state 0x78-0x80).
 * Body order follows ADDRESS order per C-44, not ascending case value:
 * case 0x80 first (.L_48), then 0x7f (.L_5c), 0x7e (.L_9c), 0x7d (.L_104),
 * 0x78 (.L_124), then 0x79-0x7c share the default body (.L_148).
 */
#include "list_owner.h"
#include "effects/effects.h"
#include "links/trigger_actions.h"
#include "request/request.h"

extern int Ov002_CountFieldCardsIncludingBattle(int player);

int Ov002_ResolveSpatialCollapse(PcTrigger *self) {
    int state = data_ov002_022ce288.result;
    int f5ac = data_ov002_022ce288.target;

    switch (state) {
    case 0x80: {
        data_ov002_022ce288.target = data_ov002_022cf16c.turnPlayer;
        return 0x7f;
    }
    case 0x7f: {
        int r = Ov002_CountFieldCardsIncludingBattle(f5ac);
        if (r <= 5) return 0x78;
        r = Ov002_CountSlotsWhere(self, fit_func_ov002_021f2ca8);
        if (r == 0) return 0x78;
        func_ov002_0226b094(f5ac, self->id);
        return 0x7e;
    }
    case 0x7e: {
        int r;
        unsigned short packed;
        r = Ov002_CountFieldCardsIncludingBattle(f5ac);
        if (r <= 5) return 0x78;
        r = Ov002_CountSlotsWhere(self, fit_func_ov002_021f2ca8);
        if (r == 0) return 0x78;
        packed = self->side | (self->slot << 8);
        func_ov002_0226b034(f5ac, self->id, packed);
        return 0x7d;
    }
    case 0x7d: {
        unsigned short v = data_ov002_022cf16c.replyValues[0];
        int b = (v >> 8) & 0xff;
        Ov002_SendSlotToGrave(self, f5ac, b);
        return 0x7e;
    }
    case 0x78:
        if (f5ac != data_ov002_022cf16c.turnPlayer) {
            return 0;
        }
        data_ov002_022ce288.target = f5ac ^ 1;
        return 0x7f;
    case 0x79:
    case 0x7a:
    case 0x7b:
    case 0x7c:
    default:
        return 0;
    }
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveSpatialCollapse)
