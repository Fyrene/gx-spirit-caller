#include "../../../src/overlay002/Ov002_CanActivateOutsideBattlePhase.c"

#include "checks.h"

int check_Ov002_CanActivateOutsideBattlePhase(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateOutsideBattlePhase();
}
