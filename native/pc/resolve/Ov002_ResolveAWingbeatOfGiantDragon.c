#include "game/ov002_duel.h"

struct Self { unsigned short id; unsigned short bit : 1; unsigned short rest : 15; unsigned short pad[3]; unsigned short flag; };
struct State { char pad[0x5a8]; int state; };
extern struct State gOv002_Chain;

extern int Ov002_CountFittingSlots(void *self);
extern void Ov002_ShowPrompt(int a, int b);
#include "links/slot_selection.h"
#include "effects/effects.h"
extern int Ov002_IsTargetPicked(void);
extern int Ov002_ReturnSlotToHand(void *, int, int);
extern int Ov002_ResolveDestroyFittingSlots(void *self);
int Ov002_ResolveAWingbeatOfGiantDragon(struct Self *self) {
    switch (gOv002_Chain.state) {
    case 0x80:
        if (!Ov002_CountFittingSlots(self)) return 0;
        Ov002_ShowPrompt(self->bit, 0x6e);
        Ov002_StartSlotSelection(self->bit, self->id, Ov002_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked()) {
            if (Ov002_ReturnSlotToHand(self, gOv002_Duel.selectedPlayer,
                              gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex)) return 0x7e;
            return 0;
        }
        return 0x80;
    case 0x7e:
        self->flag = 1;
        Ov002_ResolveDestroyFittingSlots(self);
        return 0;
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveAWingbeatOfGiantDragon)
