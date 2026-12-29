#include "../../../src/overlay002/Ov002_CanActivateTributeForFusion.c"

#include "checks.h"

int check_Ov002_CanActivateTributeForFusion(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTributeForFusion(card);
}
