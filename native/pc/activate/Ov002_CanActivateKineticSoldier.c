#include "../../../src/overlay002/Ov002_CanActivateKineticSoldier.c"

#include "checks.h"

int check_Ov002_CanActivateKineticSoldier(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateKineticSoldier(card);
}
