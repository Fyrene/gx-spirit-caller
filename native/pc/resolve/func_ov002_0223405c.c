/* func_ov002_0223405c: only when d016c+208 has bit0 clear and bit1 set, run
 * func_ov002_02233f78 (arg1 passed through); else 0. */
#include "../../../src/overlay002/ov002_core.h"
extern int func_ov002_02233f78(void *a);
int func_ov002_0223405c(void *arg0) {
    unsigned v = *(int *)(data_ov002_022d016c + 208);
    if (v & 1) return 0;
    if (!((v >> 1) & 1)) return 0;
    return func_ov002_02233f78(arg0);
}

#include "adapter.h"

GX_TRIGGER(func_ov002_0223405c)
