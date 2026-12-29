#include "game/ov002_duel.h"

struct Self {
    u16 f0;
    u16 b0 : 1;
    u16 rest : 15;
};
struct Self02243508;
struct State { char pad[0x5b8]; int phase; };
extern struct State gOv002_Chain;

extern int Ov002_CountFittingSlotsOf(void *a, int b);
extern void Ov002_ShowPrompt(int a, int b);
#include "links/slot_selection.h"
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern PcFit Ov002_FitsTwoOpposingThenOwn;

int Ov002_ChooseTwoOpposingAndOneOwn(struct Self *self) {
    switch (gOv002_Chain.phase) {
    case 0:
        if (Ov002_CountFittingSlotsOf(self, 1 - self->b0) < 2) return 0;
        if (Ov002_CountFittingSlotsOf(self, self->b0) < 1) return 0;
        Ov002_ShowPrompt(self->b0, 0x64);
        Ov002_StartSlotSelection(self->b0, self->f0, Ov002_FitsTwoOpposingThenOwn);
        gOv002_Chain.phase++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(self->b0, self->f0, Ov002_FitsTwoOpposingThenOwn);
        gOv002_Chain.phase++;
        return 0;
    case 4:
        Ov002_ShowPrompt(self->b0, 0x7c);
        Ov002_StartSlotSelection(self->b0, self->f0, Ov002_FitsTwoOpposingThenOwn);
        gOv002_Chain.phase++;
        return 0;
    case 1:
    case 3:
    case 5:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer, gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.phase++;
            return 0;
        }
        gOv002_Chain.phase--;
        return 0;
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseTwoOpposingAndOneOwn)
