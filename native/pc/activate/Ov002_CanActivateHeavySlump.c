#include "../../../src/overlay002/Ov002_CanActivateHeavySlump.c"

#include "checks.h"

int check_Ov002_CanActivateHeavySlump(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateHeavySlump(card);
}
