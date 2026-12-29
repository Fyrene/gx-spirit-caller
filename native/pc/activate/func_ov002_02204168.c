#include "../../../src/overlay002/Ov002_CanActivateTributeSelf.c"

#include "checks.h"

int check_Ov002_CanActivateTributeSelf(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTributeSelf(card);
}
