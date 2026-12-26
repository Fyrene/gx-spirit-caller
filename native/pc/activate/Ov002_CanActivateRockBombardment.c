#include "../../../src/overlay002/Ov002_CanActivateRockBombardment.c"

#include "checks.h"

int check_Ov002_CanActivateRockBombardment(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateRockBombardment(card);
}
