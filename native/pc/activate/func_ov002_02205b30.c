#include "../../../src/overlay002/Ov002_CanActivateReturnRemovedCopy.c"

#include "checks.h"

int check_Ov002_CanActivateReturnRemovedCopy(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateReturnRemovedCopy(card);
}
