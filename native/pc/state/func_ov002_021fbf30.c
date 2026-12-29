#include "chain.h"

extern LegacyEvents gOv002_Chain;

int Ov002_HasPendingEffectForCopy(int val)
{
    const LegacyEvents *events = &gOv002_Chain;
    for (u32 i = 0; i < events->primary_count; ++i) {
        if (val == events->entries[i].copy)
            return 1;
    }
    return 0;
}
