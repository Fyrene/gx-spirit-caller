#include "../../../src/overlay002/Ov002_CanActivateWithMonsterInHand.c"

#include "checks.h"

int check_Ov002_CanActivateWithMonsterInHand(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithMonsterInHand(card);
}
