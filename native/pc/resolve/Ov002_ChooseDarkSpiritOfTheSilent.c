#include "game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; };
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char pad[0x18]; int slot; };
extern struct State gOv002_Chain;
extern struct Context gOv002_Battle;
extern int gOv002_PlayerTypes[];

extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern void Ov002_ShowFieldTargetPrompt(struct Self *self, void *arg1);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseEffectTarget(struct Self *self, void *arg1, int arg2);
int Ov002_ChooseDarkSpiritOfTheSilent(struct Self *self, void *arg1) {
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_AddTarget(self, gOv002_Battle.side, gOv002_Battle.slot);
        if (gOv002_PlayerTypes[self->side] == 1) {
            return Ov002_AiChooseEffectTarget(self, arg1, self->f0);
        }
        gOv002_Chain.state++;
        return 0;
    case 1:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowFieldTargetPrompt(self, arg1);
        Ov002_StartSlotSelection(self->side, self->f0, Ov002_EffectFitsSlot);
        gOv002_Chain.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
            return 0;
        }
    default: return 1;
    }
}

#include "adapter.h"
GX_RECORDS(Ov002_ChooseDarkSpiritOfTheSilent, 0)
