#include "../../../src/overlay002/Ov002_CanActivateWithSpellCounters.c"

#include "checks.h"

int check_Ov002_CanActivateWithSpellCounters(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateWithSpellCounters(card);
}
