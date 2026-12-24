/* Local storage part of 021e2e80. Both lists share 24-byte entries. */
#include "duel_trigger.h"
extern int Ov002_AllowsDuplicateTrigger(int id);

PcInsertResult pc_insert_trigger(PcTrigger *entries, unsigned capacity, u32 *count,
                                 int secondary, u32 packed, unsigned index, u32 value)
{
    u16 id = packed;
    if (*count > capacity)
        return PC_FULL;
    if (!secondary) {
        for (unsigned i = 0; i < *count; ++i) {
            const PcTrigger *entry = &entries[i];
            if (index == ((entry->copy_bits >> 6) & 511u) && entry->id == id &&
                !Ov002_AllowsDuplicateTrigger(id))
                return PC_DUPLICATE;
        }
    }
    if (*count == capacity)
        return PC_FULL;
    unsigned side = packed >> 31, slot = (packed >> 16) & 31;
    unsigned kind = (packed >> 25) & 63, flags = (packed >> 21) & 3;
    unsigned bit14 = (packed >> 24) & 1;
    entries[(*count)++] = (PcTrigger){
        .id = id, .location = side | (slot << 1) | (kind << 6) | (flags << 12) | (bit14 << 14),
        .copy_bits = (index & 511u) << 6, .value = value
    };
    return PC_INSERTED;
}
