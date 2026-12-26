#include "../../../src/overlay002/Ov002_CanActivateBurialFromADifferentDimension.c"

#include "checks.h"

int check_Ov002_CanActivateBurialFromADifferentDimension(void *card, void *context)
{
    return Ov002_CanActivateBurialFromADifferentDimension(card, context != 0);
}
