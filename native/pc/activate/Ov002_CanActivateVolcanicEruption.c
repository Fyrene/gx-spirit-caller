#include "../../../src/overlay002/Ov002_CanActivateVolcanicEruption.c"

#include "checks.h"

int check_Ov002_CanActivateVolcanicEruption(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateVolcanicEruption(card);
}
