#include "../../../src/overlay002/Ov002_CanActivateCardShuffle.c"

#include "checks.h"

int check_Ov002_CanActivateCardShuffle(void *card, void *context)
{
    return Ov002_CanActivateCardShuffle(card, context != 0);
}
