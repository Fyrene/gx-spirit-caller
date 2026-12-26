#include "../../../src/overlay002/Ov002_CanActivateCurseOfFiend.c"

#include "checks.h"

int check_Ov002_CanActivateCurseOfFiend(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateCurseOfFiend(card);
}
