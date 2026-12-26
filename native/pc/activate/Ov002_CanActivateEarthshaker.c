#include "../../../src/overlay002/Ov002_CanActivateEarthshaker.c"

#include "checks.h"

int check_Ov002_CanActivateEarthshaker(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateEarthshaker();
}
