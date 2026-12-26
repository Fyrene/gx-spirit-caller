#include "chain.h"

/* Ov002_IsTargetStillThere. Targets six and up live in the shared ring.
 * Read the original packed word before checking the two count fields. */
int pc_target_present(const Ov002Duel *duel, const PcTrigger *trigger,
                      unsigned index, int *location, const u16 *ring)
{
    u16 target = index < 5 ? trigger->target_slots[index]
                           : ring[(trigger->extra + index - 5) % 128];
    unsigned side = target & 1, slot = (target >> 1) & 15;
    unsigned copy = (target >> 5) & 511;
    if (location) *location = side | (slot << 8);
    if (index >= trigger->target_count && index >= trigger->target_base) return 0;
    if (slot > 10) return 0;
    const Ov002CardWord *card = &duel->players[side].slots[slot].card;
    if (!card->id || copy != card->index * 2u + card->player) return 0;
    if (copy >= sizeof duel->records / sizeof duel->records[0]) return 0;
    return (target >> 14) == duel->records[copy].count;
}
