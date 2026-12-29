#include "../../../src/overlay002/Ov002_CanActivateDuringEnemyBattlePhase.c"

#include "checks.h"

int check_Ov002_CanActivateDuringEnemyBattlePhase(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDuringEnemyBattlePhase(card);
}
