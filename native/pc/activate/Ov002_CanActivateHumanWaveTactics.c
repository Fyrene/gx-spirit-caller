#include "../../../src/overlay002/Ov002_CanActivateHumanWaveTactics.c"

#include "checks.h"

int check_Ov002_CanActivateHumanWaveTactics(void *card, void *context)
{
    return Ov002_CanActivateHumanWaveTactics(card, context != 0);
}
