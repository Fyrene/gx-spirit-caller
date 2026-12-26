#include "../../../src/overlay002/Ov002_CanActivateExhaustingSpell.c"

#include "checks.h"

int check_Ov002_CanActivateExhaustingSpell(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateExhaustingSpell(card);
}
