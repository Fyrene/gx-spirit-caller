#include "../../../src/overlay002/Ov002_CanActivateNormalOrFlipSummonResponse.c"

#include "checks.h"

int check_Ov002_CanActivateNormalOrFlipSummonResponse(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateNormalOrFlipSummonResponse(card);
}
