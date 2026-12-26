#include "../../../src/overlay002/Ov002_CanActivateSerialSpell.c"

#include "checks.h"

int check_Ov002_CanActivateSerialSpell(void *card, void *context)
{
    return Ov002_CanActivateSerialSpell(card, context);
}
