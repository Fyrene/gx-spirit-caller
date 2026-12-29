#include "game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_AskYesNo(int x);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
int Ov002_ChooseOptionalSecondFieldTarget(struct Self *self) {
    switch (gOv002_Chain.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowPrompt(self->side, 0x6f);
        Ov002_StartSlotSelection(self->side, self->f0, Ov002_FitsUnchosenSlot);
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
            return 0;
        }
    case 2:
        if (Ov002_CountFittingSlots(self) <= 1) return 1;
        if (Ov002_CountFaceUpMonstersOfType(self->side, 0xf) == 0) return 1;
        Ov002_AskYesNo(0x75);
        gOv002_Chain.state++;
        return 0;
    case 3:
        if (gOv002_Duel.dialogResult == 0) return 1;
        Ov002_StartSlotSelection(self->side, self->f0, Ov002_FitsUnchosenSlot);
        gOv002_Chain.state++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        } else {
            gOv002_Chain.state -= 2;
            return 0;
        }
    }
    return 0;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseOptionalSecondFieldTarget)
