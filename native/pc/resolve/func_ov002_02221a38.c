#include "game/ov002_effect.h"
/* Ov002_ResolveApplyKindFiveToFittingSlots: for each (player<2, slot<=4), if
 * Ov002_EffectStillFitsSlot gates open, dispatch Ov002_TryAddSlotEffect with
 * (self->id, 5, self->player) as the extra payload. */
#include "../../../src/overlay002/ov002_core.h"

extern int Ov002_TryAddSlotEffect(Ov002Effect *arg0, int arg1, int arg2,
                               u16 arg3, unsigned short arg4, unsigned short arg5);

int Ov002_ResolveApplyKindFiveToFittingSlots(Ov002Effect *self) {
    int player;
    int slot;
    for (player = 0; player < 2; player++) {
        for (slot = 0; slot <= 4; slot++) {
            if (Ov002_EffectStillFitsSlot(self, player, slot) != 0) {
                Ov002_TryAddSlotEffect(self, player, slot, self->id, 5, self->player);
            }
        }
    }
    return 0;
}

#include "adapter.h"

GX_TRIGGER(Ov002_ResolveApplyKindFiveToFittingSlots)
