#include "../../../src/overlay002/Ov002_CanActivateRoyalMagicalLibrary.c"

#include "checks.h"

int check_Ov002_CanActivateRoyalMagicalLibrary(void *card, void *context)
{
    return Ov002_CanActivateRoyalMagicalLibrary(card, context != 0);
}
