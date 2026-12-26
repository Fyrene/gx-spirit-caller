/* func_ov002_0220a7b8: family 3 sibling. */
extern int func_ov002_021ff320(void *self, int arg);
extern int func_ov002_021ff354(void *self, int arg);

int func_ov002_0220a7b8(void *self, int arg) {
    if (func_ov002_021ff320(self, arg) == 0) return 0;
    return func_ov002_021ff354(self, arg) != 0;
}

#include "checks.h"

int check_func_ov002_0220a7b8(void *card, void *context)
{
    return func_ov002_0220a7b8(card, context != 0);
}
