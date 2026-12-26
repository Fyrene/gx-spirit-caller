#include "../../../src/overlay002/Ov002_CanActivateEnchantingFittingRoom.c"

#include "checks.h"

int check_Ov002_CanActivateEnchantingFittingRoom(void *card, void *context)
{
    return Ov002_CanActivateEnchantingFittingRoom(card, context != 0);
}
