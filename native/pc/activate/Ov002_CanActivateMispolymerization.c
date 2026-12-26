#include "../../../src/overlay002/Ov002_CanActivateMispolymerization.c"

#include "checks.h"

int check_Ov002_CanActivateMispolymerization(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMispolymerization(card);
}
