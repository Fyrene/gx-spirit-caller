#include "game/ov002_duel.h"

struct Entry { unsigned short id; unsigned short player:1; unsigned short index:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_DestroySlot(void *, int, int);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
#include "links/slot_selection.h"
#include "effects/effects.h"
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCoinToss(int arg0, int arg1, int arg2, int arg3);
int Ov002_ResolveTossThenSelectDestruction(struct Entry *self) {
    switch(gOv002_Chain.state) {
    case 0x80:
        Ov002_RequestCoinToss(self->player, self->index, 3, 1);
        return 0x7f;
    case 0x7f:
        if (gOv002_Duel.replyValues[1] == 0) return 0;
        if (!Ov002_CountSlotsWhere(self, fit_func_ov002_021e961c)) return 0;
        Ov002_BeginEventGroup();
        gOv002_Chain.count = 0;
        return 0x7e;
    case 0x7e:
        if (!Ov002_CountSlotsWhere(self, fit_func_ov002_021e961c)) return 0x7c;
        if (gOv002_Chain.count == 0) Ov002_ShowPrompt(self->player, 0x6d);
        Ov002_StartSlotSelection(self->player, self->id, fit_func_ov002_021e961c);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_DestroySlot(self, gOv002_Duel.selectedPlayer,
                              gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.count++;
            if (gOv002_Chain.count < gOv002_Duel.replyValues[1]) return 0x7e;
            else return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveTossThenSelectDestruction)
