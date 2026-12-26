#include "../../../src/overlay002/Ov002_CanActivateColdWave.c"

#include "checks.h"

int check_Ov002_CanActivateColdWave(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateColdWave(card);
}
