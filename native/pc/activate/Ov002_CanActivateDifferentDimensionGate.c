#include "../../../src/overlay002/Ov002_CanActivateDifferentDimensionGate.c"

#include "checks.h"

int check_Ov002_CanActivateDifferentDimensionGate(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDifferentDimensionGate(card);
}
