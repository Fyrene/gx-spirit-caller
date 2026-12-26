#include "chain.h"

extern LegacyEvents data_ov002_022ce288;

int func_ov002_021fbf30(int val)
{
    const LegacyEvents *events = &data_ov002_022ce288;
    for (u32 i = 0; i < events->primary_count; ++i) {
        if (val == events->entries[i].copy)
            return 1;
    }
    return 0;
}
