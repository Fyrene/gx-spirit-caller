#include "links/slot_selection.h"
#include "effects/effects.h"
struct Self { u16 f0; u16 bit0:1; u16 bits1:5; u16 rest:10; };
extern char data_ov002_022ce288[];
extern void func_ov002_021ae400(int a, int b);
extern u32 Ov002_DestroySlots(void *, u32);
extern int Ov002_DestroySlot(void *, int, int);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226b258(int player, int slot);
int func_ov002_02229b54(struct Self *self) {
    switch (*(int *)(data_ov002_022ce288 + 0x5a8)) {
    case 0x80:
        func_ov002_0226b258(self->bit0, self->bits1);
        return 0x7f;
    case 0x7f:
        switch (data_ov002_022cf16c.replyValues[0]) {
        case 1: case 2:
            Ov002_DestroySlots(self, func_ov002_02257750(self, fit_func_ov002_021e96a0));
            break;
        case 3: case 4: case 5:
            if (Ov002_CountSlotsWhere(self, fit_func_ov002_021e96a0)) return 0x7e;
            break;
        case 6:
            Ov002_DestroySlots(self, func_ov002_02257750(self, fit_func_ov002_021efac8));
            break;
        }
        return 0;
    case 0x7e:
        func_ov002_021ae400(self->bit0, 0x62);
        Ov002_StartSlotSelection(self->bit0, self->f0, fit_func_ov002_021e96a0);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() == 0) return 0x7e;
        Ov002_DestroySlot(self, data_ov002_022cf16c.selectedPlayer,
                              data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex);
        return 0;
    }
    return 0;
}


#include "adapter.h"

GX_TRIGGER(func_ov002_02229b54)
