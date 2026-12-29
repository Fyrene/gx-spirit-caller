#include "../../../src/overlay002/Ov002_CanActivateWithThreeCopiesAndTwoFits.c"

#include "checks.h"

int check_Ov002_CanActivateWithThreeCopiesAndTwoFits(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithThreeCopiesAndTwoFits(card);
}
