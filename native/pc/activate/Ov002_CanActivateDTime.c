#include "../../../src/overlay002/Ov002_CanActivateDTime.c"

#include "checks.h"

int check_Ov002_CanActivateDTime(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDTime(card);
}
