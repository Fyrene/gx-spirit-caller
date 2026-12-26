#include "../../../src/overlay002/Ov002_CanActivateArmoredGlass.c"

#include "checks.h"

int check_Ov002_CanActivateArmoredGlass(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateArmoredGlass(card);
}
