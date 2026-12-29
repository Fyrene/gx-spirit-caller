#include "../../../src/overlay002/Ov002_CanActivateWithOpposingZoneOrStandby.c"

#include "checks.h"

int check_Ov002_CanActivateWithOpposingZoneOrStandby(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithOpposingZoneOrStandby(card);
}
