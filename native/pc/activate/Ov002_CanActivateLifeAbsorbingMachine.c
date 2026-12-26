#include "../../../src/overlay002/Ov002_CanActivateLifeAbsorbingMachine.c"

#include "checks.h"

int check_Ov002_CanActivateLifeAbsorbingMachine(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateLifeAbsorbingMachine(card);
}
