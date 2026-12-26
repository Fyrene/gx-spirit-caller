#include "../../../src/overlay002/Ov002_CanActivateMeteorOfDestruction.c"

#include "checks.h"

int check_Ov002_CanActivateMeteorOfDestruction(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMeteorOfDestruction(card);
}
