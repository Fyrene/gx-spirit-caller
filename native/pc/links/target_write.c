/* EUR 0223dad0 and 0223db04. The original one-element view of the
 * variable output overlaps the five slots, overflow cursor and value.
 * Use the object representation to keep the 24-byte record intact. */
#include "trigger_actions.h"
#include <stddef.h>
#include <string.h>

enum { start = offsetof(PcTrigger, target_slots), limit = (sizeof(PcTrigger) - start) / sizeof(u16) };
_Static_assert(start == 8 && limit == 8 && sizeof(PcTrigger) == 24, "EUR target range");

void Ov002_AppendEffectChoice(PcTrigger *self, u16 value) {
    unsigned index = self->target_base;
    if (index >= limit) {
        pc_bad_target("result cursor", index);
    }
    self->target_base = index + 1;
    memcpy((unsigned char *)self + start + index * sizeof value, &value, sizeof value);
}

void Ov002_StoreFieldTargetCopy(PcTrigger *self, unsigned side, unsigned slot) {
    Ov002Duel *d = &gOv002_Duel;
    Ov002Player *player = &d->players[side & 1];
    if (slot >= sizeof player->slots / sizeof player->slots[0]) {
        pc_bad_target("target slot", slot);
    }
    const Ov002CardWord *card = &player->slots[slot].card;
    unsigned copy = card->index * 2u + card->player;
    if (copy >= sizeof d->records / sizeof d->records[0]) {
        pc_bad_target("target copy", copy);
    }
    u16 entry = (side & 1) | (slot << 1) | (copy << 5) | (d->records[copy].count << 14);
    Ov002_AppendEffectChoice(self, entry);
}

/* EUR 0223dc14 receives an explicit copy and always stores kind zero.
 * It must not read the field slot as 0223db04 does. */
void Ov002_StoreListTargetCopy(PcTrigger *self, unsigned side, unsigned slot, unsigned copy) {
    u16 entry = (side & 1) | ((slot & 15) << 1) | ((copy & 511) << 5);
    Ov002_AppendEffectChoice(self, entry);
}
