#include "../../../src/overlay002/Ov002_CanActivatePitchBlackPowerStone.c"

#include "checks.h"

int check_Ov002_CanActivatePitchBlackPowerStone(void *card, void *context)
{
    return Ov002_CanActivatePitchBlackPowerStone(card, context != 0);
}
