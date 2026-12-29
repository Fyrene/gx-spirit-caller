#include "../../../src/overlay002/Ov002_CanActivateFaceUpAttackEnemyToGrave.c"

#include "checks.h"

int check_Ov002_CanActivateFaceUpAttackEnemyToGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateFaceUpAttackEnemyToGrave(card);
}
