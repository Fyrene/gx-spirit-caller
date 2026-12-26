#include <nitro/os_format.h>

typedef unsigned long long u64;
#include "scene_random.h"
#include <stdlib.h>
struct Table { const char *a[12]; };
static const struct Table data_020b5ab8 = {{
    "NO","1ST","TUTO","TUME","U","CL_TT_1","CL_TT_2","CL_TT_3",
    "CL_TU_1","CL_TU_2","CL_TU_3","FINISH"
}};
extern char data_020c5ca8[], data_020c5cc8[];

void ReferenceRoom_GetScriptPath(int id, char *out) {
    if (id < 10 || id >= 22) abort();
    struct Table table = data_020b5ab8;
    if (id == 14) {
        data_02102c64.state = data_02102c64.multiplier * data_02102c64.state + data_02102c64.increment;
        OS_SPrintf(out, data_020c5ca8, table.a[id - 10], (unsigned int)(((u64)(unsigned int)(data_02102c64.state >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(out, data_020c5cc8, table.a[id - 10]);
    }
}
