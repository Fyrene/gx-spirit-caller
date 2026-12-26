#include "../../../src/overlay002/Ov002_CanActivateDoubleAttack.c"

#include "checks.h"

int check_Ov002_CanActivateDoubleAttack(void *card, void *context)
{
    return Ov002_CanActivateDoubleAttack(card, context != 0);
}
