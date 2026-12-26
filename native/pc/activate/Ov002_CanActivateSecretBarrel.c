#include "../../../src/overlay002/Ov002_CanActivateSecretBarrel.c"

#include "checks.h"

int check_Ov002_CanActivateSecretBarrel(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSecretBarrel(card);
}
