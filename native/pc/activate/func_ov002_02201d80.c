#include "../../../src/overlay002/Ov002_CanActivateOnTakingDamage.c"

#include "checks.h"

int check_Ov002_CanActivateOnTakingDamage(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnTakingDamage(card);
}
