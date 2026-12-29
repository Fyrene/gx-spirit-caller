#include "../../../src/overlay002/Ov002_CanActivateBattleLossOrStandbyRevival.c"

#include "checks.h"

int check_Ov002_CanActivateBattleLossOrStandbyRevival(void *card, void *context)
{
    return Ov002_CanActivateBattleLossOrStandbyRevival(card, context);
}
