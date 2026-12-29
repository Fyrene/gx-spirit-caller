#include "duel_commands.h"
#include "links/trigger_actions.h"

int Ov002_ResolveSendMarkedMonstersToGrave(PcTrigger *self) {
    Ov002Slot *slot;
    int i, side, j;
    if (self->flag2) return 0;

    slot = &gOv002_Duel.players[self->side & 1].slots[self->slot];
    if (self->copy != slot->card.index * 2 + slot->card.player) return 0;
    i = 0;
    do {
        side = gOv002_Duel.turnPlayer ^ i;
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

GX_TRIGGER(Ov002_ResolveSendMarkedMonstersToGrave)
