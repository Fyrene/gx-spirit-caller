#include "../../../src/overlay002/Ov002_CanActivateFutureFusion.c"

#include "checks.h"

int check_Ov002_CanActivateFutureFusion(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateFutureFusion(card);
}
