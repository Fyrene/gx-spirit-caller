#include "../../../src/overlay002/Ov002_CanActivateForcedRequisition.c"

#include "checks.h"

int check_Ov002_CanActivateForcedRequisition(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateForcedRequisition(card);
}
