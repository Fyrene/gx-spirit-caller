#include "../../../src/overlay002/Ov002_CanActivateDealOfPhantom.c"

#include "checks.h"

int check_Ov002_CanActivateDealOfPhantom(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDealOfPhantom(card);
}
