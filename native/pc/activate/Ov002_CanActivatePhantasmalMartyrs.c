#include "../../../src/overlay002/Ov002_CanActivatePhantasmalMartyrs.c"

#include "checks.h"

int check_Ov002_CanActivatePhantasmalMartyrs(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivatePhantasmalMartyrs(card);
}
