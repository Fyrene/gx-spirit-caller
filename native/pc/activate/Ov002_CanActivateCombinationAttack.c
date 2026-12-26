#include "../../../src/overlay002/Ov002_CanActivateCombinationAttack.c"

#include "checks.h"

int check_Ov002_CanActivateCombinationAttack(void *card, void *context)
{
    return Ov002_CanActivateCombinationAttack(card, context != 0);
}
