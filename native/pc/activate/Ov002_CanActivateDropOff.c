#include "../../../src/overlay002/Ov002_CanActivateDropOff.c"

#include "checks.h"

int check_Ov002_CanActivateDropOff(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDropOff(card);
}
