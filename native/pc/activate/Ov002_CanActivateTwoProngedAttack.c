#include "../../../src/overlay002/Ov002_CanActivateTwoProngedAttack.c"

#include "checks.h"

int check_Ov002_CanActivateTwoProngedAttack(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTwoProngedAttack(card);
}
