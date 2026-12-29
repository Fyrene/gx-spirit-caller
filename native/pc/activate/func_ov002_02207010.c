#include "../../../src/overlay002/Ov002_CanActivateDiscardSpellOnce.c"

#include "checks.h"

int check_Ov002_CanActivateDiscardSpellOnce(void *card, void *context)
{
    return Ov002_CanActivateDiscardSpellOnce(card, context);
}
