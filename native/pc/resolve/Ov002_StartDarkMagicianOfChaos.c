/* Ov002_StartDarkMagicianOfChaos: return -1 if 021ff500(arg0, arg1) fails, else forward
 * to 021f4a84. */
extern int check_func_ov002_021ff500(void *arg0, void *arg1);
extern int func_ov002_021f4a84(void *arg0, void *arg1);

int Ov002_StartDarkMagicianOfChaos(void *arg0, void *arg1) {
    if (check_func_ov002_021ff500(arg0, arg1) == 0)
        return -1;
    return func_ov002_021f4a84(arg0, arg1);
}

#include "adapter.h"
GX_RECORDS(Ov002_StartDarkMagicianOfChaos, 0)
