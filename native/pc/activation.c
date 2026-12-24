#include "activation.h"

/* Ov002_CanActivateEffect, after lookup of a non-empty effect record. */
int pc_can_activate(const Ov002Duel *duel, PcActivation *event, void *card,
                    void *context, PcActivationCheck check, PcSlotCheck fits)
{
    void *saved = event->owner;
    if (check) {
        event->owner = card;
        int result = check(card, context);
        event->owner = saved;
        if (!result || result > 1)
            return result != 0;
    }

    *event->fit_flag = 0;
    if (!fits)
        return 1;

    event->owner = card;
    for (int side = 0; side < 2; ++side) {
        for (int slot = 0; slot <= 10; ++slot) {
            if (!(duel->players[side].slots[slot].flags & 4) &&
                fits(card, side, slot)) {
                event->owner = saved;
                return 1;
            }
        }
    }
    event->owner = saved;
    return 0;
}
