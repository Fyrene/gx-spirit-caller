/* 021e72a8 moves only the first matching trigger into the chain. */
#include "dispatch.h"
#include "commands/screen.h"
#include <stdlib.h>
int func_ov002_021b4b64(int id);
int func_ov002_021e72a8(void) {
    LegacyEvents *e = &data_ov002_022ce288;
    /* The secondary list starts at 32 inside the primary storage.
     * Keep the EUR write before the shift even when their ranges overlap. */
    if (e->primary_count > sizeof e->entries / sizeof e->entries[0])
        abort();
    e->secondary_count = 0;
    for (unsigned i = 0; i < e->primary_count; i++) {
        if (func_ov002_021b4b64(e->entries[i].id)) {
            func_ov002_0229cd70(&e->entries[32 + e->secondary_count++], &e->entries[i],
                                sizeof(PcTrigger));
            for (; i + 1 < e->primary_count; i++)
                func_ov002_0229cd70(&e->entries[i], &e->entries[i + 1], sizeof(PcTrigger));
            e->primary_count--;
            break;
        }
    }
    e->chain_active = e->secondary_count > 0;
    e->chain_step = 0;
    return 1;
}
