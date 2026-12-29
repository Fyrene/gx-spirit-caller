#include "chain.h"
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

extern LegacyEvents gOv002_Chain;
_Static_assert(offsetof(LegacyEvents, chain_active)==0x598, "EUR effect dispatch");
int Ov002_StartPendingChain(void)
{
    LegacyEvents *events = &gOv002_Chain;
    if (!pc_promote_triggers(events->entries, &events->primary_count,
                             &events->secondary_count, &events->chain_active,
                             &events->chain_step)) {
        fputs("Invalid pending trigger count\n", stderr);
        abort();
    }
    return 1;
}
