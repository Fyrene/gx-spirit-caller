#include "../../../src/overlay002/Ov002_CanActivateWithHandSendCost.c"

#include "checks.h"

int check_Ov002_CanActivateWithHandSendCost(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithHandSendCost(card);
}
