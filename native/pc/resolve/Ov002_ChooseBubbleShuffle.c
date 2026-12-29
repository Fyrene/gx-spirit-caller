#include "game/ov002_duel.h"

struct Card {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Card *self, int player, int slot);
#include "fits/fits.h"

int Ov002_ChooseBubbleShuffle(struct Card *self) {
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(self->bit, 0x7c);
        Ov002_StartSlotSelection(self->bit, self->id, fit_func_ov002_021f27b4);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->bit, 0x64);
        Ov002_StartSlotSelection(self->bit, self->id, fit_func_ov002_021f208c);
        gOv002_Chain.state++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, gOv002_Duel.selectedPlayer,
                gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
            return 0;
        }
    default:
        return 1;
    }
}

#include "adapter.h"
GX_TRIGGER(Ov002_ChooseBubbleShuffle)
