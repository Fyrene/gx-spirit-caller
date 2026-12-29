#include "game/ov002_duel.h"

struct Self { u16 id; u16 side:1; u16 pad:15; u16 x4; struct { u16 low:8; u16 high:8; } x6; char p[12]; u32 a:9; u32 b:1; u32 c:1; u32 d:1; u32 rest:20; };
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;
extern int gOv002_PlayerTypes[];

extern int Ov002_AskYesNo(int x);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
int Ov002_ChooseUpToTwoWithSeparatePrompts(struct Self *self) {
    switch (gOv002_Chain.state) {
    case 0:
        if (self->side != self->d && self->side == self->b && Ov002_CountFittingSlots(self)) {
            if (gOv002_PlayerTypes[self->side] == 1) gOv002_Duel.dialogResult = 1;
            else Ov002_AskYesNo(0x13a);
            gOv002_Chain.state++;
            return 0;
        }
        return 1;
    case 1:
    case 4:
        if (!gOv002_Duel.dialogResult) return 1;
        Ov002_StartSlotSelection(self->side, self->id, Ov002_FitsUnchosenSlot);
        gOv002_Chain.state++;
        return 0;
    case 2:
    case 5:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            if (Ov002_CountFittingSlots(self) >= 2 && self->x6.high < 2) {
                gOv002_Chain.state++;
                return 0;
            }
            return 1;
        }
        gOv002_Chain.state -= 2;
        return 0;
    case 3:
        if (gOv002_PlayerTypes[self->side] == 1) gOv002_Duel.dialogResult = 1;
        else Ov002_AskYesNo(0x13b);
        gOv002_Chain.state++;
        return 0;
    default: return 0;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseUpToTwoWithSeparatePrompts)
