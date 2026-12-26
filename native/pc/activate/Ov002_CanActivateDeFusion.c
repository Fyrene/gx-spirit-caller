#include "../../../src/overlay002/Ov002_CanActivateDeFusion.c"

#include "checks.h"

int check_Ov002_CanActivateDeFusion(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateDeFusion();
}
