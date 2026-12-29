/* Local storage part of 021e2e80. Both lists share 24-byte entries. */
#include "duel_trigger.h"
extern int Ov002_AllowsDuplicateTrigger(int id);

PcInsertResult pc_insert_trigger(PcTrigger *entries, unsigned capacity, u32 *count,
                                 int secondary, u32 packed, unsigned index, u32 value)
{
    u16 id = packed;
    if (!secondary) {
        /* EUR can reject a duplicate before reaching an invalid entry. */
        for (unsigned i = 0; i < *count && i < capacity; ++i) {
            const PcTrigger *entry = &entries[i];
            if (index == ((entry->copy_bits >> 6) & 511u) && entry->id == id &&
                !Ov002_AllowsDuplicateTrigger(id))
                return PC_DUPLICATE;
        }
    }
    if (*count >= capacity)
        return PC_FULL;
    PcTrigger *entry = &entries[*count];
    ++*count;
    *entry = (PcTrigger){0};
    entry->id = id;
    entry->side = packed >> 31;
    entry->flag14 = (packed & 0x1000000u) >> 24;
    /* EUR assigns three source bits to a two-bit field. */
    entry->mode = (packed & 0xe00000u) >> 21;
    entry->slot = (packed & 0x1f0000u) >> 16;
    entry->kind = (packed & 0x7e000000u) >> 25;
    entry->copy = index;
    entry->value = value;
    return PC_INSERTED;
}

/* 021e71a4. The original break occurs before advancing i for entry 16.
 * Keep the resulting overlap, including the retained last entry. */
int pc_promote_triggers(PcTrigger entries[48], u32 *primary, u32 *secondary,
                        int *active, int *step)
{
    if (*primary > 48)
        return 0;
    unsigned i;
    *secondary = 0;
    for (i = 0; i < *primary; ++i) {
        entries[32 + i] = entries[i];
        if (++*secondary == 16)
            break;
    }
    *primary -= i;
    for (unsigned j = 0; j < *primary; ++j)
        entries[j] = entries[i + j];
    *active = *secondary > 0;
    *step = 0;
    return 1;
}
