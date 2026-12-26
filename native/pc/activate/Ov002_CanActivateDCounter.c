#include "../../../src/overlay002/Ov002_CanActivateDCounter.c"

#include "checks.h"

int check_Ov002_CanActivateDCounter(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateDCounter(card);
}
