#include "../../../src/overlay002/Ov002_CanActivateWithDarkMagician.c"

#include "checks.h"

int check_Ov002_CanActivateWithDarkMagician(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithDarkMagician(card);
}
