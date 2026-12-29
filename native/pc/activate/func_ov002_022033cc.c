#include "../../../src/overlay002/Ov002_CanActivateWithEitherRequiredAlly.c"

#include "checks.h"

int check_Ov002_CanActivateWithEitherRequiredAlly(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithEitherRequiredAlly(card);
}
