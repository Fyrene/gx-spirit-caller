#include "../../../src/overlay002/Ov002_CanActivateContractWithExodia.c"

#include "checks.h"

int check_Ov002_CanActivateContractWithExodia(void *card, void *context)
{
    return Ov002_CanActivateContractWithExodia(card, context != 0);
}
