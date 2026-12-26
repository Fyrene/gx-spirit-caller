#include "../../../src/overlay002/Ov002_CanActivateMagicalDimension.c"

#include "checks.h"

int check_Ov002_CanActivateMagicalDimension(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMagicalDimension(card);
}
