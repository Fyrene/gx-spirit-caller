#include "../../../src/overlay002/Ov002_CanActivateFrozenSoul.c"

#include "checks.h"

int check_Ov002_CanActivateFrozenSoul(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateFrozenSoul(card);
}
