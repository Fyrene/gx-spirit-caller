#include "../../../src/overlay002/Ov002_CanActivateReturnSoul.c"

#include "checks.h"

int check_Ov002_CanActivateReturnSoul(void *card, void *context)
{
    return Ov002_CanActivateReturnSoul(card, context != 0);
}
