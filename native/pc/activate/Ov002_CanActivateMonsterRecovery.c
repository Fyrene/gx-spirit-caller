#include "../../../src/overlay002/Ov002_CanActivateMonsterRecovery.c"

#include "checks.h"

int check_Ov002_CanActivateMonsterRecovery(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMonsterRecovery(card);
}
