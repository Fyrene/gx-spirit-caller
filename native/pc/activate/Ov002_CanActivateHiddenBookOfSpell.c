#include "../../../src/overlay002/Ov002_CanActivateHiddenBookOfSpell.c"

#include "checks.h"

int check_Ov002_CanActivateHiddenBookOfSpell(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateHiddenBookOfSpell(card);
}
