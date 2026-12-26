/* func_ov002_021ff540: true if either word func_ov002_0220eb00 fills is set. */
extern void func_ov002_0220eb00(void *a, int *out);
int func_ov002_021ff540(void *arg0) {
    int buf[2];
    func_ov002_0220eb00(arg0, buf);
    return buf[0] != 0 || buf[1] != 0;
}

#include "checks.h"

int check_func_ov002_021ff540(void *card, void *context)
{
    (void)context;
    return func_ov002_021ff540(card);
}
