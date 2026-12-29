#include "../../../src/overlay002/Ov002_CanActivateSendMonsterAndHitSpellTrap.c"

#include "checks.h"

int check_Ov002_CanActivateSendMonsterAndHitSpellTrap(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSendMonsterAndHitSpellTrap(card);
}
