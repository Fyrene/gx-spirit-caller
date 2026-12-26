#include "../../../src/overlay002/Ov002_CanActivateEarthboundSpiritsInvitation.c"

#include "checks.h"

int check_Ov002_CanActivateEarthboundSpiritsInvitation(void *card, void *context)
{
    return Ov002_CanActivateEarthboundSpiritsInvitation(card, context != 0);
}
