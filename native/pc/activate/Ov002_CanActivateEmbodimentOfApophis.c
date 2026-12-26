/* Ov002_CanActivateEmbodimentOfApophis: only when the global phase (d016c+3320) is 2 or 4, run
 * func_ov002_02206780 (arg1 passed through); else 0. */
#include "../../../src/overlay002/ov002_core.h"
extern int func_ov002_02206780(void *a, int b);
int Ov002_CanActivateEmbodimentOfApophis(void *arg0, int arg1) {
    int v = *(int *)(data_ov002_022d016c + 3320);
    if (v != 2 && v != 4) return 0;
    return func_ov002_02206780(arg0, arg1);
}

#include "checks.h"

int check_Ov002_CanActivateEmbodimentOfApophis(void *card, void *context)
{
    return Ov002_CanActivateEmbodimentOfApophis(card, context != 0);
}
