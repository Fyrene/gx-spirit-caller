#include "../../../src/overlay002/Ov002_CanActivateDiceReRoll.c"

#include "checks.h"

int check_Ov002_CanActivateDiceReRoll(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDiceReRoll(card);
}
