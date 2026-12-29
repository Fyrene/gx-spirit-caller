extern char gOv002_Chain[];
extern int Ov002_CanActivateWithDistinctChainIds(void *a, int b);
extern int Ov002_CanActivateSpecialSummonFromList(void *a, int b);

int Ov002_CanActivateMiraculousRebirth(void *a, int b) {
    if (*(int *)(gOv002_Chain + 0x484) + 1 < 4) return 0;
    if (Ov002_CanActivateWithDistinctChainIds(a, b) == 0) return 0;
    return Ov002_CanActivateSpecialSummonFromList(a, b);
}

#include "checks.h"

int check_Ov002_CanActivateMiraculousRebirth(void *card, void *context)
{
    return Ov002_CanActivateMiraculousRebirth(card, context != 0);
}
