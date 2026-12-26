#include "../../../src/overlay002/Ov002_CanActivateDiffusionWaveMotion.c"

#include "checks.h"

int check_Ov002_CanActivateDiffusionWaveMotion(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDiffusionWaveMotion(card);
}
