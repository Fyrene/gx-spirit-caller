#include "../../../src/overlay002/Ov002_CanActivateWhileSameEquipAttached.c"

#include "checks.h"

int check_Ov002_CanActivateWhileSameEquipAttached(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWhileSameEquipAttached(card);
}
