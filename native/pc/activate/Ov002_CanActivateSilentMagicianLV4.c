#include "../../../src/overlay002/Ov002_CanActivateSilentMagicianLV4.c"

#include "checks.h"

int check_Ov002_CanActivateSilentMagicianLV4(void *card, void *context)
{
    return Ov002_CanActivateSilentMagicianLV4(card, context != 0);
}
