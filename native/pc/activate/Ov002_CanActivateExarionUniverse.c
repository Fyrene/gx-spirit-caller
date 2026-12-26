#include "../../../src/overlay002/Ov002_CanActivateExarionUniverse.c"

#include "checks.h"

int check_Ov002_CanActivateExarionUniverse(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateExarionUniverse(card);
}
