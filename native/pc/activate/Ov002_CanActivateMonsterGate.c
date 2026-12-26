#include "../../../src/overlay002/Ov002_CanActivateMonsterGate.c"

#include "checks.h"

int check_Ov002_CanActivateMonsterGate(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMonsterGate(card);
}
