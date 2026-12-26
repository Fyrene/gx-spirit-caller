#include "../../../src/overlay002/Ov002_CanActivateThePuppetMagicOfDarkRuler.c"

#include "checks.h"

int check_Ov002_CanActivateThePuppetMagicOfDarkRuler(void *card, void *context)
{
    return Ov002_CanActivateThePuppetMagicOfDarkRuler(card, context != 0);
}
