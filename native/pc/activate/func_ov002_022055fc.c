#include "../../../src/overlay002/Ov002_CanActivateEnemyOwnedMonsterToGrave.c"

#include "checks.h"

int check_Ov002_CanActivateEnemyOwnedMonsterToGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateEnemyOwnedMonsterToGrave(card);
}
