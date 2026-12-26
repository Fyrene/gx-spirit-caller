#include "../../../src/overlay002/Ov002_CanActivateRitualForegone.c"

#include "checks.h"

int check_Ov002_CanActivateRitualForegone(void *card, void *context)
{
    return Ov002_CanActivateRitualForegone(card, context != 0);
}
