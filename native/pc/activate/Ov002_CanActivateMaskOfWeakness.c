#include "../../../src/overlay002/Ov002_CanActivateMaskOfWeakness.c"

#include "checks.h"

int check_Ov002_CanActivateMaskOfWeakness(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMaskOfWeakness(card);
}
