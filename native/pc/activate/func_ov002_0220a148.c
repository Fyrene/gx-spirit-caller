#include "../../../src/overlay002/Ov002_CanActivateDuringEnemyTurnThroughBattle.c"

#include "checks.h"

int check_Ov002_CanActivateDuringEnemyTurnThroughBattle(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDuringEnemyTurnThroughBattle(card);
}
