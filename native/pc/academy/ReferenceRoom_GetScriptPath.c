#include <nitro/os_format.h>

typedef unsigned long long u64;
#include "scene_random.h"
#include <stdlib.h>
struct Table { const char *a[12]; };
static const struct Table gReferenceRoomScriptNames = {{
    "NO","1ST","TUTO","TUME","U","CL_TT_1","CL_TT_2","CL_TT_3",
    "CL_TU_1","CL_TU_2","CL_TU_3","FINISH"
}};
extern char gKabayamaScriptPathFormat[], gReferenceRoomScriptFormat[];

void ReferenceRoom_GetScriptPath(int id, char *out) {
    if (id < 10 || id >= 22) abort();
    struct Table table = gReferenceRoomScriptNames;
    if (id == 14) {
        gRandom.state = gRandom.multiplier * gRandom.state + gRandom.increment;
        OS_SPrintf(out, gKabayamaScriptPathFormat, table.a[id - 10], (unsigned int)(((u64)(unsigned int)(gRandom.state >> 32) * 3) >> 32) + 1);
    } else {
        OS_SPrintf(out, gReferenceRoomScriptFormat, table.a[id - 10]);
    }
}
