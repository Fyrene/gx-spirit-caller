#include "../../../src/overlay002/Ov002_CanActivateOnInsectBattleLoss.c"

#include "checks.h"

int check_Ov002_CanActivateOnInsectBattleLoss(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateOnInsectBattleLoss(card);
}
