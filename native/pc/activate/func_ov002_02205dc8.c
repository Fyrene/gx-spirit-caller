#include "../../../src/overlay002/Ov002_CanActivateOnOpposingBattleLoss.c"

#include "checks.h"

int check_Ov002_CanActivateOnOpposingBattleLoss(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnOpposingBattleLoss(card);
}
