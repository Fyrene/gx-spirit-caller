#include "../../../src/overlay002/Ov002_CanActivateSummonAfterOwnBattleLoss.c"

#include "checks.h"

int check_Ov002_CanActivateSummonAfterOwnBattleLoss(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSummonAfterOwnBattleLoss(card);
}
