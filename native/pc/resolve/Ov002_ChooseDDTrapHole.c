#include "game/ov002_duel.h"

struct Self {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_AddTarget(struct Self *self, int side, int slot);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);

int Ov002_ChooseDDTrapHole(struct Self *self) {
    int side, slot;
    switch (gOv002_Chain.state) {
    case 0:
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot <= 4; slot++) {
                if (Ov002_EffectFitsSlot(self, side, slot)) {
                    Ov002_AddTarget(self, side, slot);
                    gOv002_Chain.state++;
                    return 0;
                }
            }
        }
        return 1;
    case 1:
        Ov002_ShowPrompt(self->bit, 0x7b);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(self->bit, self->id, Ov002_FitsUnchosenSlot);
        gOv002_Chain.state++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer,
                gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            return 1;
        }
        gOv002_Chain.state -= 2;
        return 0;
    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseDDTrapHole)
