#include "../../../src/overlay002/Ov002_CanActivateElementalBurst.c"

#include "checks.h"

int check_Ov002_CanActivateElementalBurst(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateElementalBurst(card);
}
