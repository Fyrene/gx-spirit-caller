#include "../../../src/overlay002/Ov002_CanActivateShareThePain.c"

#include "checks.h"

int check_Ov002_CanActivateShareThePain(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateShareThePain(card);
}
