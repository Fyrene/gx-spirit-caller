#include "../../../src/overlay002/Ov002_CanActivateDiscardSpellWithFreeZone.c"

#include "checks.h"

int check_Ov002_CanActivateDiscardSpellWithFreeZone(void *card, void *context)
{
    return Ov002_CanActivateDiscardSpellWithFreeZone(card, context);
}
