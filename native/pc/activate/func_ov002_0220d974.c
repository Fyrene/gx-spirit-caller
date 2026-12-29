#include "../../../src/overlay002/Ov002_CanActivateAgainstOtherCombatant.c"

#include "checks.h"

int check_Ov002_CanActivateAgainstOtherCombatant(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateAgainstOtherCombatant(card);
}
