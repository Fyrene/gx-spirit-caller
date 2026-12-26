#include "../../../src/overlay002/Ov002_CanActivateDimensionDistortion.c"

#include "checks.h"

int check_Ov002_CanActivateDimensionDistortion(void *card, void *context)
{
    return Ov002_CanActivateDimensionDistortion(card, context != 0);
}
