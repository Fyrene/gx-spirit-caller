#include "../../../src/overlay002/Ov002_CanActivateMakiu.c"

#include "checks.h"

int check_Ov002_CanActivateMakiu(void *card, void *context)
{
    (void)context;
    return Ov002_CanActivateMakiu(card);
}
