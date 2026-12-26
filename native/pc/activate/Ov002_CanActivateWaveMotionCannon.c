#include "../../../src/overlay002/Ov002_CanActivateWaveMotionCannon.c"

#include "checks.h"

int check_Ov002_CanActivateWaveMotionCannon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWaveMotionCannon(card);
}
