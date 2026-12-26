#include "../../../src/overlay002/Ov002_CanActivateTrapDustshoot.c"

#include "checks.h"

int check_Ov002_CanActivateTrapDustshoot(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateTrapDustshoot(card);
}
