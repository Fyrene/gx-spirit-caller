/* func_ov002_021f81a4: route arg0 by slot kind (bits 5..9 of +2) — <=4 to the
 * default handler (021f4a4c), else the special one (021f5824); arg1 passed through. */
#include "../../../src/overlay002/ov002_core.h"
extern int func_ov002_021f5824(void *a, void *b);
extern int func_ov002_021f4a4c(void *a, int b);
int func_ov002_021f81a4(void *arg0, void *arg1) {
    if ((((unsigned)*(u16 *)((char *)arg0 + 2)) << 26 >> 27) <= 4)
        return func_ov002_021f4a4c(arg0, arg1 != 0);
    return func_ov002_021f5824(arg0, arg1);
}

#include "adapter.h"
GX_RECORDS(func_ov002_021f81a4, 0)
