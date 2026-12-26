#include "../../../src/overlay002/Ov002_CanActivateDimensionhole.c"

#include "checks.h"

int check_Ov002_CanActivateDimensionhole(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDimensionhole(card);
}
