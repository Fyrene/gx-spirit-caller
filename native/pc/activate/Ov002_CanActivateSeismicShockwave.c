#include "../../../src/overlay002/Ov002_CanActivateSeismicShockwave.c"

#include "checks.h"

int check_Ov002_CanActivateSeismicShockwave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSeismicShockwave(card);
}
