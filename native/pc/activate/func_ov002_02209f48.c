#include "../../../src/overlay002/Ov002_CanActivateSendSelfForTwoZones.c"

#include "checks.h"

int check_Ov002_CanActivateSendSelfForTwoZones(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSendSelfForTwoZones(card);
}
