/* func_ov002_02203df4: family 3 sibling. */
extern int func_ov002_021ff400(void *self, int arg);
extern int func_ov002_021ff354(void *self, int arg);

int func_ov002_02203df4(void *self, int arg) {
    if (func_ov002_021ff400(self, arg) == 0) return 0;
    return func_ov002_021ff354(self, arg) != 0;
}

#include "checks.h"

int check_func_ov002_02203df4(void *card, void *context)
{
    return func_ov002_02203df4(card, context != 0);
}
