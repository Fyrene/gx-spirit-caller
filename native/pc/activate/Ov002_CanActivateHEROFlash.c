#include "../../../src/overlay002/Ov002_CanActivateHEROFlash.c"

#include "checks.h"

int check_Ov002_CanActivateHEROFlash(void *card, void *context)
{
    return Ov002_CanActivateHEROFlash(card, context != 0);
}
