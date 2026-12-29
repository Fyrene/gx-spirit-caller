#include "game/ov002_duel.h"
#include "adapter.h"

struct Self { u16 id; u16 side:1; u16 rest:15; };
struct Ov002Self;
struct node;
struct Node;
struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

#include "links/slot_selection.h"
extern int Ov002_IsTargetStillThere(struct Node *, int, int *);
extern u16 Ov002_GetTargetSlot(struct node *, int);
extern int Ov002_EffectStillFitsSlot(void *, int, int);
extern int Ov002_TributeSlot(void *, int, int);
extern int Ov002_CountSlotsWhere(void *, PcFit *);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
extern void Ov002_ShowPrompt(int, int);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_DestroySlot(void *, int, int);
int Ov002_ResolveTributeTargetThenDestroy(struct Self *self) {
    PcFit *callback;
    int limit;
    int event;
    switch (self->id) {
    case 0x179f:
        callback = fit_func_ov002_021e96a0;
        event = 0x62;
        limit = 1;
        break;
    case 0x17b8:
        callback = fit_func_ov002_021ebe88;
        event = 0x8e;
        limit = 2;
        break;
    default: pc_bad_effect_id(__func__, self->id);
    }
    switch (gOv002_Chain.state) {
    case 0x80: {
        unsigned int packed;
        int low, high;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) == 0) break;
        packed = Ov002_GetTargetSlot((struct node *)self, 0);
        low = packed & 0xff;
        high = ((u16)packed >> 8) & 0xff;
        if (Ov002_EffectStillFitsSlot(self, low, high) == 0) break;
        if (Ov002_TributeSlot(self, low, high) == 0) break;
        return Ov002_CountSlotsWhere(self, callback) ? 0x7f : 0;
    }
    case 0x7f: {
        int r = Ov002_CountSlotsWhere(self, callback);
        if (r == 0) return 0;
        Ov002_BeginEventGroup();
        gOv002_Chain.count = 0;
        return 0x7e;
    }
    case 0x7e:
        if (gOv002_Chain.count == 0) Ov002_ShowPrompt(self->side, event);
        Ov002_StartSlotSelection(self->side, self->id, callback);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked()) {
            Ov002_DestroySlot(self, gOv002_Duel.selectedPlayer,
                              gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            if (++gOv002_Chain.count < limit) return 0x7e;
            return 0x7c;
        }
        return gOv002_Chain.count ? 0x7c : 0x7e;
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTributeTargetThenDestroy)
