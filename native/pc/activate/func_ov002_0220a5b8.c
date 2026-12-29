#include "../../../src/overlay002/Ov002_CanActivateSendSelfForThreeInGrave.c"

#include "checks.h"

int check_Ov002_CanActivateSendSelfForThreeInGrave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateSendSelfForThreeInGrave(card);
}
