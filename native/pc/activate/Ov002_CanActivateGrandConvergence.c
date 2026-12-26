#include "../../../src/overlay002/Ov002_CanActivateGrandConvergence.c"

#include "checks.h"

int check_Ov002_CanActivateGrandConvergence(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateGrandConvergence(card);
}
