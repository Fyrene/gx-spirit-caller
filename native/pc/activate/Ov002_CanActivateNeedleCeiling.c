#include "../../../src/overlay002/Ov002_CanActivateNeedleCeiling.c"

#include "checks.h"

int check_Ov002_CanActivateNeedleCeiling(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateNeedleCeiling(card);
}
