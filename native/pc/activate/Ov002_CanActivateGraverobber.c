#include "../../../src/overlay002/Ov002_CanActivateGraverobber.c"

#include "checks.h"

int check_Ov002_CanActivateGraverobber(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateGraverobber(card);
}
