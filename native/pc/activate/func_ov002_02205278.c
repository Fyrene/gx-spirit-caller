#include "../../../src/overlay002/Ov002_CanActivateSummonTwoFromList.c"

#include "checks.h"

int check_Ov002_CanActivateSummonTwoFromList(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSummonTwoFromList(card);
}
