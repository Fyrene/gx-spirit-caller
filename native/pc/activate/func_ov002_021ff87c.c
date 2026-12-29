#include "../../../src/overlay002/Ov002_CanActivateStandbyTributeForTwoTargets.c"

#include "checks.h"

int check_Ov002_CanActivateStandbyTributeForTwoTargets(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateStandbyTributeForTwoTargets(card);
}
