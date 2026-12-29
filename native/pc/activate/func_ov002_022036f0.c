#include "../../../src/overlay002/Ov002_CanActivateInDefencePosition.c"

#include "checks.h"

int check_Ov002_CanActivateInDefencePosition(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateInDefencePosition(card);
}
