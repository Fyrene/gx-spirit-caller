#include "../../../src/overlay002/Ov002_CanActivateSilentSwordsmanLV5.c"

#include "checks.h"

int check_Ov002_CanActivateSilentSwordsmanLV5(void *card, void *context)
{
    return Ov002_CanActivateSilentSwordsmanLV5(card, context != 0);
}
