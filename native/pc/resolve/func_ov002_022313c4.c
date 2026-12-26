#include "game/ov002_duel.h"

struct Entry { unsigned short id; unsigned short player:1; unsigned short index:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce288;

extern void func_ov002_021ae400(int a, int b);
extern int Ov002_DestroySlot(void *, int, int);
extern void func_ov002_021e2b3c(void);
extern void func_ov002_021e2c5c(void);
#include "links/slot_selection.h"
#include "effects/effects.h"
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226b22c(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022313c4(struct Entry *self) {
    switch(data_ov002_022ce288.state) {
    case 0x80:
        func_ov002_0226b22c(self->player, self->index, 3, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf16c.replyValues[1] == 0) return 0;
        if (!Ov002_CountSlotsWhere(self, fit_func_ov002_021e961c)) return 0;
        func_ov002_021e2b3c();
        data_ov002_022ce288.count = 0;
        return 0x7e;
    case 0x7e:
        if (!Ov002_CountSlotsWhere(self, fit_func_ov002_021e961c)) return 0x7c;
        if (data_ov002_022ce288.count == 0) func_ov002_021ae400(self->player, 0x6d);
        Ov002_StartSlotSelection(self->player, self->id, fit_func_ov002_021e961c);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_DestroySlot(self, data_ov002_022cf16c.selectedPlayer,
                              data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
            data_ov002_022ce288.count++;
            if (data_ov002_022ce288.count < data_ov002_022cf16c.replyValues[1]) return 0x7e;
            else return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        func_ov002_021e2c5c();
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(func_ov002_022313c4)
