#include "../../../src/overlay002/Ov002_CanActivateOnEnemyAttackAcrossSides.c"

#include "checks.h"

int check_Ov002_CanActivateOnEnemyAttackAcrossSides(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnEnemyAttackAcrossSides(card);
}
