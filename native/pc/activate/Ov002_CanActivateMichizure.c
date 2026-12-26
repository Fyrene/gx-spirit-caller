#include "../../../src/overlay002/Ov002_CanActivateMichizure.c"

#include "checks.h"

int check_Ov002_CanActivateMichizure(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMichizure(card);
}
