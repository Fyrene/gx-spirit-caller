#include "../../../src/overlay002/Ov002_CanActivateAgainstFaceUpDefender.c"

#include "checks.h"

int check_Ov002_CanActivateAgainstFaceUpDefender(void *card, void *context)
{
    (void)card;
    (void)context;
    return Ov002_CanActivateAgainstFaceUpDefender();
}
