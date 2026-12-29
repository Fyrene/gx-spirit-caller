#include "../../../src/overlay002/Ov002_CanActivateSummonFromListIfFlagClear.c"

#include "checks.h"

int check_Ov002_CanActivateSummonFromListIfFlagClear(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSummonFromListIfFlagClear(card);
}
