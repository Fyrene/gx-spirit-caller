#include "../../../src/overlay002/Ov002_CanActivateMiracleJurassicEgg.c"

#include "checks.h"

int check_Ov002_CanActivateMiracleJurassicEgg(void *card, void *context)
{
    return Ov002_CanActivateMiracleJurassicEgg(card, context != 0);
}
