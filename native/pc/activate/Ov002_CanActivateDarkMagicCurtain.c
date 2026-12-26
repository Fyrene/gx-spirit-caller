#include "../../../src/overlay002/Ov002_CanActivateDarkMagicCurtain.c"

#include "checks.h"

int check_Ov002_CanActivateDarkMagicCurtain(void *card, void *context)
{
    return Ov002_CanActivateDarkMagicCurtain(card, context != 0);
}
