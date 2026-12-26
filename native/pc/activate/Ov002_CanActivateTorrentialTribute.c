#include "../../../src/overlay002/Ov002_CanActivateTorrentialTribute.c"

#include "checks.h"

int check_Ov002_CanActivateTorrentialTribute(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTorrentialTribute(card);
}
