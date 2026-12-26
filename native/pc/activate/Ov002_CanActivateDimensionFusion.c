#include "../../../src/overlay002/Ov002_CanActivateDimensionFusion.c"

#include "checks.h"

int check_Ov002_CanActivateDimensionFusion(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDimensionFusion(card);
}
