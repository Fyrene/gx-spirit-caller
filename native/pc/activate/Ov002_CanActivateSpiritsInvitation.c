#include "../../../src/overlay002/Ov002_CanActivateSpiritsInvitation.c"

#include "checks.h"

int check_Ov002_CanActivateSpiritsInvitation(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSpiritsInvitation(card);
}
