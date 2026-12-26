#include "../../../src/overlay002/Ov002_CanActivateClayCharge.c"

#include "checks.h"

int check_Ov002_CanActivateClayCharge(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateClayCharge(card);
}
