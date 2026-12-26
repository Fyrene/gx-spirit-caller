#include "../../../src/overlay002/Ov002_CanActivateSpatialCollapse.c"

#include "checks.h"

int check_Ov002_CanActivateSpatialCollapse(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSpatialCollapse(card);
}
