extern char data_ov002_022d016c[];
/* Ov002_CanActivateEmbodimentOfApophis: only when the global phase (d016c+3320) is 2 or 4, run
 * Ov002_CanActivateSummonTrapMonster (arg1 passed through); else 0. */
#include "../../../src/overlay002/ov002_core.h"
int Ov002_CanActivateEmbodimentOfApophis(void *arg0, void *arg1) {
    int v = *(int *)(data_ov002_022d016c + 3320);
    if (v != 2 && v != 4) return 0;
    return Ov002_CanActivateSummonTrapMonster(arg0, arg1);
}

#include "checks.h"

int check_Ov002_CanActivateEmbodimentOfApophis(void *card, void *context)
{
    return Ov002_CanActivateEmbodimentOfApophis(card, context);
}
