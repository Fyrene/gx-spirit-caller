#include "../../../src/overlay002/Ov002_CanActivateDShield.c"

#include "checks.h"

int check_Ov002_CanActivateDShield(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDShield(card);
}
