#include "../../../src/overlay002/Ov002_CanActivateTargetAttacker.c"

#include "checks.h"

int check_Ov002_CanActivateTargetAttacker(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTargetAttacker(card);
}
