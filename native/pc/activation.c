#include "activation.h"
#include "list_owner.h"
#include <stdio.h>
#include <stdlib.h>

/* The legacy owner word at 0x48c cannot hold a native address.
 * A chain owns its trigger until replaced. Nested checks borrow it. */
static PcTrigger *current_owner;

PcTrigger *pc_swap_list_owner(PcTrigger *next)
{
    PcTrigger *previous = current_owner;
    current_owner = next;
    return previous;
}

PcTrigger *pc_list_owner(void)
{
    if (!current_owner) {
        fputs("Card list requires an active trigger\n", stderr);
        abort();
    }
    return current_owner;
}

/* Ov002_CanActivateEffect, after lookup of a non-empty effect record. */
int pc_can_activate(const Ov002Duel *duel, PcActivation *event, void *card,
                    void *context, PcActivationCheck check, PcSlotCheck fits)
{
    void *saved = event->owner;
    if (check) {
        event->owner = card;
        PcTrigger *previous = pc_swap_list_owner(card);
        int result = check(card, context);
        pc_swap_list_owner(previous);
        event->owner = saved;
        if (!result || result > 1)
            return result != 0;
    }

    *event->fit_flag = 0;
    if (!fits)
        return 1;

    event->owner = card;
    PcTrigger *previous = pc_swap_list_owner(card);
    for (int side = 0; side < 2; ++side) {
        for (int slot = 0; slot <= 10; ++slot) {
            if (!(duel->players[side].slots[slot].flags & 4) &&
                fits(card, side, slot)) {
                pc_swap_list_owner(previous);
                event->owner = saved;
                return 1;
            }
        }
    }
    pc_swap_list_owner(previous);
    event->owner = saved;
    return 0;
}
