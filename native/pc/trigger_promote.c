#include "chain.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern LegacyEvents data_ov002_022ce288;
_Static_assert(offsetof(LegacyEvents, chain_active)==0x598, "EUR effect dispatch");
int func_ov002_021e71a4(void)
{
    LegacyEvents *events = &data_ov002_022ce288;
    if (!pc_promote_triggers(events->entries, &events->primary_count,
                             &events->secondary_count, &events->chain_active,
                             &events->chain_step)) {
        fputs("Invalid pending trigger count\n", stderr);
        abort();
    }
    return 1;
}
