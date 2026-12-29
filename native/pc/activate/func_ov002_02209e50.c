#include "../../../src/overlay002/Ov002_CanActivateOnSummonWithListMinimum.c"

#include "checks.h"

int check_Ov002_CanActivateOnSummonWithListMinimum(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnSummonWithListMinimum(card);
}
