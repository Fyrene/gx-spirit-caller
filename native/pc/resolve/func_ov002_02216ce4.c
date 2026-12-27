#include "duel_commands.h"
#include "links/trigger_actions.h"

int func_ov002_02216ce4(PcTrigger *self) {
    Ov002Slot *slot;
    int i, side, j;
    if (self->flag2) return 0;

    slot = &data_ov002_022cf16c.players[self->side & 1].slots[self->slot];
    if (self->copy != slot->card.index * 2 + slot->card.player) return 0;
    i = 0;
    do {
        side = data_ov002_022cf16c.turnPlayer ^ i;
        j = 0;
        do {
            if (Ov002_SlotHasEffect(side, j, 0x12ea))
                Ov002_SendSlotToGrave(self, side, j);
            j++;
        } while (j < 5);
        i++;
    } while (i < 2);
    return 0;
}

#include "adapter.h"

GX_TRIGGER(func_ov002_02216ce4)
