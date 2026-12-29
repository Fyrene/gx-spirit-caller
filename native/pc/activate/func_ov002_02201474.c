#include "../../../src/overlay002/Ov002_CanActivateWithFreeMonsterZone.c"

#include "checks.h"

int check_Ov002_CanActivateWithFreeMonsterZone(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithFreeMonsterZone(card);
}
