#include "../../../src/overlay002/Ov002_CanActivateDarknessApproaches.c"

#include "checks.h"

int check_Ov002_CanActivateDarknessApproaches(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDarknessApproaches(card);
}
