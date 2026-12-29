#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 rest:15; u16 pad; u16 f6; };
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern int gOv002_PlayerTypes[];
extern void Ov002_ShowPrompt(int a, int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int Ov002_CountFittingSlots(void *self);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int Ov002_CountFittingSlotsOf(void *a, int b);
#include "links/slot_selection.h"
#include "resolve/adapter.h"
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
int Ov002_ChooseOptionalDistinctTargets(struct Self *self) {
    int limit, message, other;
    int next;
    other = 0;
    switch (self->id) {
    case 0x17e2: limit = 2; message = 0x8d; next = 0x21; break;
    case 0x17ec: limit = 3; other = 1; message = 0x73; next = 0x75; break;
    default: pc_bad_effect_id(__func__, self->id);
    }
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        if (other) {
            if (gOv002_PlayerTypes[self->side] == 1)
                gOv002_Duel.dialogResult = 1;
            else
                Ov002_AskYesNo(message);
        } else {
            Ov002_ShowPrompt(self->side, message);
            gOv002_Duel.dialogResult = 1;
        }
        gOv002_Chain.state++;
        return 0;
    case 1:
    case 4:
        if (gOv002_Duel.dialogResult == 0) return 1;
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsUnchosenSlot);
        gOv002_Chain.state++;
        return 0;
    case 2:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            if (Ov002_CountSlotsWhere(self, Ov002_FitsUnchosenSlot) == 0) return 1;
            if (limit <= (int)((unsigned)self->f6 << 16 >> 24)) return 1;
            gOv002_Chain.state = 3;
            return 0;
        }
        gOv002_Chain.state -= 2;
        return 0;
    case 3:
        if (gOv002_PlayerTypes[self->side] == 1) {
            gOv002_Duel.dialogResult = Ov002_CountFittingSlotsOf(self, 1 - self->side) > (int)((unsigned)self->f6 << 16 >> 24);
        } else {
            Ov002_AskYesNo(next);
        }
        gOv002_Chain.state++;
        return 0;
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseOptionalDistinctTargets)
