#include "../../../src/overlay002/Ov002_CanActivateLinearAcceleratorCannon.c"

#include "checks.h"

int check_Ov002_CanActivateLinearAcceleratorCannon(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateLinearAcceleratorCannon(card);
}
