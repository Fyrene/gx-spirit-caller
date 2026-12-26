#include "../../../src/overlay002/Ov002_CanActivateMonsterReborn.c"

#include "checks.h"

int check_Ov002_CanActivateMonsterReborn(void *card, void *context)
{
    return Ov002_CanActivateMonsterReborn(card, context != 0);
}
