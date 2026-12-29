#include "../../../src/overlay002/Ov002_CanActivateWithExactlyThreeFits.c"

#include "checks.h"

int check_Ov002_CanActivateWithExactlyThreeFits(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithExactlyThreeFits(card);
}
