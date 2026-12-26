#include "list_owner.h"
extern int func_ov002_021ff3bc(void *, int);

extern int func_ov002_02212e8c(void *x);
extern int func_ov002_022287c4(void *self);

int func_ov002_02234650(void *self, int arg1) {
    int f5a8 = data_ov002_022ce288.result;

    if (f5a8 != 0x7f) {
        if (f5a8 != 0x80)
            goto ret0_only;
        if (func_ov002_021ff3bc(self, arg1) == 0)
            return 0;
        func_ov002_022287c4(self);
        return 0x7f;
    }
    func_ov002_02212e8c(self);
    return 0;
ret0_only:
    return 0;
}

#include "adapter.h"

GX_CONTEXT_FLAG(func_ov002_02234650)
