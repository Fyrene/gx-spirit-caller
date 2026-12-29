#include "game/ov002_duel.h"

struct Flags { u16 bit0:1; u16 slot:5; u16 rest:10; };
struct Self { u16 id; struct Flags flags; };
struct State { char pad[0x5b4]; int step; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1,
				     int (*arg2)(void *, int, int));
extern int Ov002_IsTargetPicked(void);
extern int Ov002_EffectFitsSlot(void *a0, int a1, int a2);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern void Ov002_BeginEventGroup(void);
extern void Ov002_EndEventGroup(void);
int Ov002_StartCathedralOfNobles(struct Self *self) {
    switch (gOv002_Chain.step) {
    case 0:
        Ov002_ShowPrompt(self->flags.bit0, 0x3a);
        Ov002_StartSlotSelection(self->flags.bit0, self->id,
                                 Ov002_EffectFitsSlot);
        gOv002_Chain.step++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            gOv002_Chain.step++;
            return 0;
        } else {
            gOv002_Chain.step--;
            return 0;
        }
    case 2: {
        int c, b, a;
        a = gOv002_Duel.selectedPlayer;
        b = gOv002_Duel.selectedArea;
        c = gOv002_Duel.selectedIndex;
        Ov002_BeginEventGroup();
        Ov002_SendSlotWithoutSourceId(self, a, b + c);
        Ov002_SendSlotWithoutSourceId(self, self->flags.bit0, self->flags.slot);
        Ov002_EndEventGroup();
        return 1;
    }
    }
    return 1;
}

#include "adapter.h"
GX_TRIGGER(Ov002_StartCathedralOfNobles)
