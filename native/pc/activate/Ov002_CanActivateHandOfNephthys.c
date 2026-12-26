#include "../../../src/overlay002/Ov002_CanActivateHandOfNephthys.c"

#include "checks.h"

int check_Ov002_CanActivateHandOfNephthys(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateHandOfNephthys(card);
}
