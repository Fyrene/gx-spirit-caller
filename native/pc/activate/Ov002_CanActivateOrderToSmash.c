#include "../../../src/overlay002/Ov002_CanActivateOrderToSmash.c"

#include "checks.h"

int check_Ov002_CanActivateOrderToSmash(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOrderToSmash(card);
}
