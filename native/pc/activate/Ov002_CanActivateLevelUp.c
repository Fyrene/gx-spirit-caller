#include "../../../src/overlay002/Ov002_CanActivateLevelUp.c"

#include "checks.h"

int check_Ov002_CanActivateLevelUp(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateLevelUp(card);
}
