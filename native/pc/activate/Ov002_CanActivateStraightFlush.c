#include "../../../src/overlay002/Ov002_CanActivateStraightFlush.c"

#include "checks.h"

int check_Ov002_CanActivateStraightFlush(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateStraightFlush(card);
}
